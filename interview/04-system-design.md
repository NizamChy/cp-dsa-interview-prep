# 04 — System design (L3/L4 level)

For **new grad / L3** loops a dedicated system design round is usually not included, but design-flavored
follow-ups ("how would this work for a billion users?") are common. For **L4+** expect at least one 45-minute
design round. The goal is not a "correct" architecture; it is a **reasoned sequence of trade-offs** that you drive.

## Part 1 — Fundamentals

### Scalability

| Concept | Key points |
|---|---|
| Vertical scaling | Bigger machine. Simple, but has a ceiling and is a single point of failure. |
| Horizontal scaling | More machines behind a load balancer. Needs **stateless** app servers (state in DB/cache). |
| Latency vs throughput | Latency = time per request (p50/p99). Throughput = requests per second (QPS). |
| Availability | "Nines": 99.9% ≈ 8.8 h downtime/year, 99.99% ≈ 53 min/year. Achieved via redundancy + failover. |
| Stateless services | Any server can handle any request → easy scaling, rolling deploys, auto-scaling. |

### Load balancing

* **L4** (transport: IP/port) vs **L7** (application: HTTP path, headers, cookies).
* Algorithms: round robin, weighted round robin, least connections, consistent hashing (for sticky/cache-affine routing).
* Health checks remove dead servers. LBs themselves are replicated (active-passive or anycast DNS).

### Caching

| Strategy | How | Trade-off |
|---|---|---|
| Cache-aside (lazy) | App reads cache → on miss reads DB and fills cache | Simple; first read slow; stale data possible |
| Write-through | Write to cache and DB together | Fresh cache; higher write latency |
| Write-back (write-behind) | Write to cache, flush to DB later | Fast writes; risk of data loss |
| Eviction | LRU, LFU, TTL | Choose by access pattern |

Problems: **stale data** (use TTL + invalidate on write), **thundering herd / cache stampede** (request coalescing,
jittered TTLs), **hot keys** (replicate hot keys, local in-process cache).
Where: browser → CDN → reverse proxy → application cache (Redis/Memcached) → DB buffer cache.

### CDN

* Caches static content (images, video, JS/CSS) at edge locations close to users.
* Push (you upload) vs pull (CDN fetches from origin on first miss). Invalidate with versioned URLs (`app.v42.js`).

### Databases: SQL vs NoSQL

| | Relational (SQL) | NoSQL (key-value, document, wide-column, graph) |
|---|---|---|
| Schema | Fixed, normalized | Flexible / denormalized |
| Transactions | ACID, multi-row joins | Often single-key atomicity; some offer transactions |
| Scaling | Vertical + read replicas; sharding is manual work | Designed for horizontal partitioning |
| Query | Rich ad-hoc SQL, joins | Access-pattern driven; limited joins |
| Good for | Payments, inventory, relationships with integrity | Huge scale, simple access patterns, time series, feeds, sessions |
| Examples | PostgreSQL, MySQL, Spanner (distributed SQL) | Cassandra, DynamoDB, Bigtable, MongoDB, Redis |

Rule of thumb in an interview: start with SQL unless the access pattern or scale clearly needs NoSQL, then say why.

### Replication

* **Leader–follower:** writes go to the leader, reads can go to followers. Replication lag → stale reads
  ("read-your-writes" by reading from leader after a write).
* **Multi-leader:** writes in several regions; must resolve conflicts (last-write-wins, CRDTs).
* **Leaderless (quorum):** write to W replicas, read from R; if R + W > N, a read overlaps the latest write.
* Synchronous replication = durable but slower; asynchronous = fast but can lose recent writes on failover.

### Sharding (partitioning)

| Method | Pros | Cons |
|---|---|---|
| Range (e.g. by user_id ranges, time) | Range scans are easy | Hot spots (newest time range gets all writes) |
| Hash(key) mod N | Even distribution | Resharding moves almost everything when N changes |
| Consistent hashing | Adding a node moves only ~1/N of keys | Slightly more complex; use virtual nodes for balance |
| Directory/lookup service | Flexible placement | Extra hop; the directory must be highly available |

Choose the **shard key** from the dominant query (e.g. `user_id` for "my messages"). Cross-shard queries and
transactions are expensive — design to avoid them.

### Consistency and CAP

* **CAP:** during a network **P**artition you must choose **C**onsistency (refuse some requests) or
  **A**vailability (serve possibly stale data). Without partitions, the real trade-off is latency vs consistency (PACELC).
* Consistency models: **strong/linearizable** (reads see latest write), **read-your-writes**, **monotonic reads**,
  **eventual** (replicas converge).
* Pick per feature: bank balance → strong; like counts, feeds → eventual is fine.

### Message queues and async processing

* Decouple producers from consumers, absorb spikes, retry failures (Kafka, Pub/Sub, RabbitMQ, SQS).
* Delivery: at-most-once, **at-least-once** (most common → make consumers **idempotent**), exactly-once (expensive).
* Use for: sending email/notifications, fan-out of feed updates, video processing, analytics pipelines.
* Dead-letter queue for poison messages; monitor consumer lag.

### Rate limiting

| Algorithm | Idea | Notes |
|---|---|---|
| Token bucket | Bucket refills at r tokens/s up to capacity b; request takes a token | Allows bursts up to b; most common |
| Leaky bucket | Queue drained at a fixed rate | Smooth output, no bursts |
| Fixed window counter | Count per user per minute | Burst of 2× at window boundaries |
| Sliding window log | Store timestamps, count those in the last window | Exact, memory heavy |
| Sliding window counter | Weighted mix of current and previous window counts | Good approximation, O(1) memory |

### Consistent hashing

* Hash both nodes and keys onto a ring (e.g. 0 … 2^32−1). A key belongs to the first node clockwise.
* Adding/removing a node remaps only the keys between it and its predecessor (~K/N keys).
* **Virtual nodes:** each physical node appears at 100+ points on the ring → even load, smooth rebalancing.
* Used in: distributed caches, Dynamo/Cassandra partitioning, sharded load balancing.

### Back-of-the-envelope numbers

| Quantity | Approximate value |
|---|---|
| L1 cache reference | 1 ns |
| Main memory reference | 100 ns |
| Read 1 MB sequentially from memory | ~10–250 µs (modern hardware vs the classic "numbers every programmer should know" table) |
| SSD random read | ~100 µs |
| Round trip within a data center | ~0.5 ms |
| Read 1 MB sequentially from SSD | ~1 ms |
| Disk seek (HDD) | ~10 ms |
| Round trip across continents | ~100–150 ms |
| Seconds per day | 86,400 ≈ 10^5 |
| 1 M requests/day | ≈ 12 QPS average (peak ≈ 2–3× average) |
| 1 B requests/day | ≈ 12,000 QPS average |
| char / int / long / UUID | 1 / 4 / 8 / 16 bytes |
| One server (rough) | 1k–10k simple QPS; 64–512 GB RAM |

Estimation recipe: users × actions per user per day ÷ 10^5 = average QPS; × object size × retention = storage.

## Part 2 — The interview framework (45 minutes)

| Minutes | Step | Output |
|---|---|---|
| 0–5 | **Requirements** — functional (what it does) and non-functional (scale, latency, availability, consistency) | Bullet list; explicitly out-of-scope items |
| 5–10 | **Estimates** — users, QPS (read/write), storage, bandwidth | 4–6 numbers |
| 10–15 | **API** — main endpoints with parameters | 3–5 signatures |
| 15–20 | **Data model** — entities, keys, SQL vs NoSQL choice | Tables/collections with keys |
| 20–30 | **High-level design** — clients, LB, services, DB, cache, queues | Box diagram, request flow for the main use case |
| 30–40 | **Deep dive** — the hardest component (the interviewer often picks) | Detailed design + alternatives |
| 40–45 | **Bottlenecks & trade-offs** — SPOFs, hot spots, failure modes, monitoring | What breaks first and how you'd fix it |

Habits: drive the conversation, state assumptions, give numbers, name the trade-off every time you choose
("I'll use a NoSQL store because writes are 10× reads and we only query by key; we lose ad-hoc queries").

## Part 3 — Six worked designs (outlines)

### 1. URL shortener (like bit.ly)

* **Requirements:** shorten a long URL → short code; redirect; optional custom alias and expiry; analytics (click count).
  Non-functional: very read-heavy (100:1), low-latency redirects, high availability, codes not guessable in sequence.
* **Estimates:** 100 M new URLs/month ≈ 40 writes/s; reads ≈ 4,000/s. 5 years ≈ 6 B URLs × ~500 B ≈ 3 TB.
* **API:** `POST /urls {longUrl, customAlias?, expiresAt?} → {shortUrl}`; `GET /{code} → 301/302 redirect`.
* **Data model:** `urls(code PK, long_url, user_id, created_at, expires_at)`. Key-value store fits (lookup by code).
* **Code generation:** base62 with 7 chars → 62^7 ≈ 3.5 × 10^12 codes. Options: (a) hash(long URL) truncated +
  collision check; (b) global counter → base62 (use a range allocator: each server grabs a block of 1 M ids, so
  no single counter bottleneck; shuffle/encrypt the id if codes must not be sequential); (c) pre-generated key service.
* **High level:** client → LB → stateless app servers → cache (code → URL, LRU) → KV store. Analytics events go to a
  queue → aggregation job.
* **Bottlenecks / trade-offs:** 301 (cacheable by browsers, fewer hits, less analytics) vs 302 (every click
  reaches you); hot links → cache + CDN; expiry cleanup via lazy delete + background job; abuse (spam/phishing
  checks, rate limit per user).

### 2. Rate limiter (API gateway level)

* **Requirements:** limit each client (API key / user / IP) to N requests per window; return HTTP 429 with
  `Retry-After`; distributed across many gateway servers; low overhead (< 1 ms); configurable rules.
* **API:** internal `allow(clientId, ruleId) → bool`; rules config `{endpoint, limit, window}`.
* **Data model:** per client key in Redis: token bucket `{tokens, lastRefillTs}` or sliding window counters.
* **High level:** request → gateway → limiter middleware → shared Redis cluster (sharded by client id) → backend.
  Rules loaded from a config service and cached locally.
* **Details:** token bucket update must be atomic (Redis Lua script / INCR with expiry). Clock skew → use Redis
  server time.
* **Trade-offs:** centralized store = accurate but adds a network hop; local in-memory limits = fast but approximate
  (each of k servers gets N/k). Fail-open (availability) vs fail-closed (protection) when Redis is down — usually
  fail-open for user APIs.

### 3. News feed (like a social media home timeline)

* **Requirements:** post content; follow users; see a feed of followed users' posts, newest/ranked first; pagination.
  Non-functional: feed load < 200 ms, eventual consistency OK, huge read volume.
* **Estimates:** 300 M DAU, 10 feed loads/day → ~35k QPS reads; 1 post/user/day → ~3.5k QPS writes.
* **API:** `POST /posts`, `GET /feed?cursor=…&limit=20`, `POST /follow/{userId}`.
* **Data model:** `posts(post_id, author_id, content, created_at)` (sharded by post_id/author), `follows(follower,
  followee)`, `feed_cache(user_id → list of post_ids)`.
* **Fan-out on write (push):** when a user posts, append the post id to every follower's feed cache. Fast reads; very
  expensive for celebrities with millions of followers.
* **Fan-out on read (pull):** build the feed at read time by merging recent posts of followees (k-way merge with a
  heap). Cheap writes; slow reads.
* **Hybrid (typical answer):** push for normal users, pull for celebrities, merge at read time. Fan-out via a queue
  and workers.
* **Bottlenecks:** hot celebrity posts (cache), ranking service latency, media in object storage + CDN, cursor-based
  pagination (not offsets).

### 4. Chat system (1:1 and small groups)

* **Requirements:** send/receive messages in real time, delivery to offline users later, message history,
  online presence, read receipts (optional). Ordering within a conversation.
* **Estimates:** 50 M DAU × 40 messages/day ≈ 2 B messages/day ≈ 23k writes/s; ~100 B each → 200 GB/day.
* **API:** WebSocket `send {conversationId, clientMsgId, text}`, server push `message {...}`; REST
  `GET /conversations/{id}/messages?before=…`.
* **Data model:** `messages(conversation_id, message_id, sender_id, text, created_at)` partitioned by
  `conversation_id`, clustered by `message_id` (time-sortable id like a Snowflake id) → wide-column store
  (Cassandra/Bigtable) for write-heavy append + range reads.
* **High level:** clients keep a persistent **WebSocket** to a chat server (stateful connection layer). A session
  service maps user → chat server. Sender's server persists the message, then routes it to the recipient's server
  (via a pub/sub); if the recipient is offline, a push notification service is triggered.
* **Details:** `clientMsgId` for idempotent retries (dedupe); per-conversation sequence numbers for ordering;
  presence via heartbeats with timeouts.
* **Trade-offs:** WebSocket vs long polling; group chat fan-out cost for big groups; end-to-end encryption limits
  server-side search.

### 5. Web crawler

* **Requirements:** crawl billions of pages, respect `robots.txt` and politeness (per-host rate limits), avoid
  duplicates, refresh pages periodically, store content for indexing.
* **Estimates:** 1 B pages/month ≈ 400 pages/s; 500 KB/page → ~500 TB/month raw.
* **Components:** seed URLs → **URL frontier** (priority queues by importance + per-host queues for politeness) →
  DNS resolver (cached) → fetchers → content parser → **dedupe** (content fingerprint / SimHash for near-duplicates)
  → store in object storage → link extractor → URL filter (seen-URL set via Bloom filter + DB) → back to frontier.
* **Details:** one host is handled by one worker queue → easy politeness; recrawl priority from change frequency;
  handle traps (infinite calendars) with depth limits and URL normalization.
* **Trade-offs:** BFS vs priority-based crawling; Bloom filter false positives (skip a few new URLs) vs memory;
  distributed frontier partitioned by host hash.

### 6. Typeahead / autocomplete

* **Requirements:** as the user types, return the top 5–10 completions for the prefix within ~100 ms; ranked by
  popularity (and maybe personalization/freshness); handle 10k+ QPS.
* **Estimates:** 10 M DAU × 10 searches × ~6 keystrokes ≈ 600 M requests/day ≈ 7k QPS (peaks ×3).
* **API:** `GET /suggest?q=goo&limit=10 → ["google", "good morning", ...]`.
* **Data structure:** a **trie** where each node stores its precomputed **top-k completions** → a query is O(len(prefix)).
  Alternatively a key-value map `prefix → top-k list` for prefixes up to length ~10–20.
* **Pipeline:** search logs → offline aggregation (counts per query, e.g. weekly with decay) → build trie/prefix
  table → deploy as immutable snapshots to serving nodes (sharded by first characters, replicated).
* **Serving:** client debounces keystrokes (~50–100 ms), caches results per prefix; CDN/browser cache for very
  common prefixes.
* **Trade-offs:** freshness (trending queries need a faster streaming path) vs rebuild cost; filtering offensive
  suggestions; sharding by prefix creates hot shards (`"a"`, `"s"`) → split hot ranges further.

## Checklist for every design answer

- [ ] Functional + non-functional requirements written, scope agreed
- [ ] QPS, storage and read/write ratio estimated
- [ ] API defined
- [ ] Data model and storage choice justified
- [ ] Diagram walks through the main request end to end
- [ ] Caching, replication and sharding discussed where they matter
- [ ] At least one deep dive done properly
- [ ] Failure modes, single points of failure, monitoring/alerting mentioned
- [ ] Every choice paired with its trade-off
