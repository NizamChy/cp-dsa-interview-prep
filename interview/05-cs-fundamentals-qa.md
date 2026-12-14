# 05 — CS fundamentals Q&A

Short, interview-style answers. Recruiter screens and phone screens sometimes include quick knowledge checks,
and these topics come up as follow-ups in coding and design rounds. Answer in 2–4 sentences, then offer an example.

Contents: [OOP & design patterns](#oop--design-patterns) · [Operating systems](#operating-systems) ·
[Concurrency](#concurrency) · [Networking](#networking) · [Databases](#databases) · [C++](#c-specifics)

---

## OOP & design patterns

**1. What are the four pillars of OOP?**
Encapsulation (hide state behind an interface), abstraction (expose *what*, hide *how*), inheritance (reuse/extend a
base type), polymorphism (one interface, many implementations — via virtual functions or templates).

**2. Composition vs inheritance — which do you prefer?**
Prefer composition ("has-a"): it is more flexible, avoids fragile base classes and deep hierarchies. Use inheritance
for a true "is-a" relationship where substitutability holds (Liskov).

**3. What are the SOLID principles?**
Single responsibility; Open/closed (extend without modifying); Liskov substitution (subtypes usable wherever the
base is); Interface segregation (small specific interfaces); Dependency inversion (depend on abstractions, inject them).

**4. Abstract class vs interface?**
An interface declares behavior only (in C++: a class with only pure virtual functions). An abstract class can also
hold state and shared implementation. A class can implement many interfaces but usually extends one base.

**5. Overloading vs overriding?**
Overloading: same name, different parameters, resolved at compile time. Overriding: a derived class redefines a
virtual function with the same signature, resolved at run time through the vtable.

**6. Explain the Singleton pattern and its problems.**
Ensures one instance with global access. Problems: hidden global state, hard to test/mock, lifetime and
thread-safety issues. In C++ a function-local `static` is thread-safe since C++11 (Meyers singleton). Prefer
dependency injection.

**7. Factory vs Builder?**
Factory decides *which* concrete class to create behind a common interface. Builder constructs a complex object
step by step (many optional parameters), avoiding telescoping constructors.

**8. Observer pattern — where is it used?**
Subjects notify registered observers on state change (event listeners, pub/sub, UI data binding). Watch out for
memory leaks from forgotten subscriptions and for update storms.

**9. Strategy pattern?**
Encapsulate interchangeable algorithms behind an interface and pick one at run time (e.g. different pricing or
compression strategies). In C++ often just a `std::function` or a template parameter.

**10. Decorator vs Adapter vs Proxy?**
Decorator adds behavior while keeping the interface (logging wrapper). Adapter converts one interface into another
(legacy API). Proxy controls access to an object with the same interface (lazy loading, caching, access control).

---

## Operating systems

**11. Process vs thread?**
A process has its own address space, file descriptors and resources; a thread is an execution unit inside a process
sharing its memory with other threads. Threads are cheaper to create and switch, but share bugs (races); processes
give isolation.

**12. What happens during a context switch?**
The kernel saves the CPU state (registers, program counter, stack pointer) of the running task into its control
block, picks the next task, and restores its state. Switching between processes also switches the page tables
(and may flush the TLB), which is why it is more expensive than switching threads.

**13. What does `fork()` do? `exec()`?**
`fork()` creates a child process as a copy of the parent (copy-on-write pages); it returns 0 in the child and the
child's PID in the parent. `exec()` replaces the current process image with a new program. Shells use fork + exec.

**14. Name common CPU scheduling algorithms.**
FCFS (simple, convoy effect), Shortest Job First (optimal average wait, needs burst estimates, starvation),
Round Robin (time slices, good response time), Priority scheduling (starvation → aging), Multilevel feedback queue
(adapts priorities; used by real OSes). Linux's CFS approximates fair sharing with a red-black tree of run time.

**15. Preemptive vs non-preemptive scheduling?**
Preemptive: the OS can interrupt a running task (timer interrupt) — better responsiveness. Non-preemptive: a task
runs until it blocks or yields.

**16. What is a deadlock? Necessary conditions?**
A set of threads each waiting for a resource held by another. Coffman conditions (all four needed): mutual exclusion,
hold and wait, no preemption, circular wait.

**17. How do you prevent or handle deadlocks?**
Break a condition: acquire locks in a global order (breaks circular wait), acquire all at once or use `try_lock`
with back-off, timeouts. Avoidance: Banker's algorithm. Detection: find cycles in the wait-for graph, then recover.

**18. Livelock and starvation?**
Livelock: threads keep changing state in response to each other without progress (two people stepping aside
repeatedly). Starvation: a thread never gets the resource because others are always preferred (fix with fairness or aging).

**19. Stack vs heap memory?**
Stack: per-thread, LIFO, automatic lifetime, very fast allocation, limited size (MBs). Heap: shared, manual or
smart-pointer-managed lifetime, slower allocation, fragmentation possible, large.

**20. What is virtual memory?**
Each process sees a private, contiguous address space; the OS and MMU map virtual pages to physical frames. Benefits:
isolation, more address space than RAM (pages swapped to disk), shared libraries, copy-on-write, memory-mapped files.

**21. Paging and page tables?**
Memory is split into fixed-size pages (commonly 4 KB). A page table maps virtual page numbers to physical frames;
multi-level page tables save memory. The **TLB** caches recent translations; a TLB miss requires a page-table walk.

**22. What is a page fault?**
An access to a page not currently mapped in RAM. The OS loads it from disk (major fault) or maps an already-present
page (minor fault), then restarts the instruction. An invalid address results in a segmentation fault.

**23. Thrashing?**
The working sets of running processes don't fit in RAM, so the system spends most of its time paging. Fixes: reduce
the number of processes, add memory, improve locality.

**24. Page replacement algorithms?**
FIFO (Belady's anomaly), Optimal (theoretical: evict the page used farthest in the future), LRU (good, expensive to
do exactly), Clock / second-chance (practical LRU approximation).

**25. Internal vs external fragmentation?**
Internal: wasted space inside an allocated block (allocating 4 KB for 100 bytes). External: free memory split into
small non-contiguous holes. Paging removes external fragmentation for physical memory.

**26. What is a system call?**
The controlled entry from user mode into kernel mode to request an OS service (read, write, open, fork, mmap).
It costs a mode switch, so batching I/O (buffering) matters.

---

## Concurrency

**27. What is a race condition?**
The result depends on the timing of unsynchronized accesses to shared data where at least one is a write — e.g.
two threads doing `count++` (read-modify-write) and losing an update. In C++ such a data race is undefined behavior.

**28. Mutex vs semaphore?**
A mutex gives exclusive access and is owned by the thread that locked it. A counting semaphore allows up to N
concurrent holders and can be signalled by any thread — used for resource pools and signalling. A binary semaphore
resembles a mutex but has no ownership.

**29. What is a critical section?**
Code that accesses shared state and must not be executed by more than one thread at a time; protect it with a
lock and keep it short.

**30. Explain the producer–consumer problem and a solution.**
Producers add to a bounded buffer, consumers remove. Use a mutex for the buffer plus two condition variables
(`notFull`, `notEmpty`), or two semaphores (`empty = N`, `full = 0`) plus a mutex. Always wait in a loop to handle
spurious wake-ups:

```cpp
std::mutex m; std::condition_variable notEmpty, notFull; std::queue<int> q; const size_t CAP = 100;
void produce(int x) {
    std::unique_lock<std::mutex> lk(m);
    notFull.wait(lk, [&] { return q.size() < CAP; });
    q.push(x);
    notEmpty.notify_one();
}
int consume() {
    std::unique_lock<std::mutex> lk(m);
    notEmpty.wait(lk, [&] { return !q.empty(); });
    int x = q.front(); q.pop();
    notFull.notify_one();
    return x;
}
```

**31. What is a condition variable?**
A primitive that lets a thread sleep until a condition on shared state becomes true; always used with a mutex and a
predicate check, since wake-ups can be spurious.

**32. Spinlock vs mutex?**
A spinlock busy-waits — good only for very short critical sections on multi-core CPUs. A mutex puts the thread to
sleep, costing a context switch but freeing the CPU.

**33. What are atomics? When are they enough?**
Operations that complete indivisibly (`std::atomic<int>::fetch_add`, compare-and-swap). Enough for single counters,
flags and lock-free structures; not for invariants spanning several variables — use a lock then.

**34. Readers–writers lock?**
Allows many concurrent readers or one writer (`std::shared_mutex`). Good for read-heavy data; beware writer starvation.

**35. Thread pool — why?**
Reuses a fixed set of worker threads pulling tasks from a queue; avoids thread creation cost and bounds
concurrency.

**36. Concurrency vs parallelism?**
Concurrency: structuring a program as independently progressing tasks (can be on one core). Parallelism:
actually executing simultaneously on multiple cores.

---

## Networking

**37. Explain the TCP/IP layers.**
Application (HTTP, DNS) → Transport (TCP, UDP; ports) → Internet/Network (IP; routing) → Link (Ethernet, Wi-Fi;
MAC addresses). The OSI model splits this into 7 layers.

**38. TCP vs UDP?**
TCP: connection-oriented, reliable, ordered, flow and congestion control; higher latency (web, email, file transfer).
UDP: connectionless, no guarantees, low overhead (DNS, video calls, gaming, QUIC builds on it).

**39. TCP three-way handshake? Closing?**
SYN → SYN-ACK → ACK establishes sequence numbers. Closing uses FIN/ACK in each direction (four-way), and the side that
closes first waits in TIME_WAIT.

**40. How does TCP provide reliability and congestion control?**
Sequence numbers, acknowledgements, retransmission on timeout or duplicate ACKs, sliding-window flow control
(receiver window). Congestion control: slow start, congestion avoidance (additive increase, multiplicative decrease),
fast retransmit/recovery.

**41. HTTP vs HTTPS?**
HTTPS is HTTP over TLS: encryption, integrity and server authentication via certificates signed by a trusted CA. The
TLS handshake negotiates keys (asymmetric crypto) and then uses fast symmetric encryption.

**42. HTTP/1.1 vs HTTP/2 vs HTTP/3?**
1.1: text, keep-alive, one request at a time per connection (head-of-line blocking). 2: binary framing, multiplexed
streams on one TCP connection, header compression. 3: runs over QUIC (UDP), removing TCP head-of-line blocking and
speeding up connection setup.

**43. Common HTTP methods and status codes?**
GET (read, safe, idempotent), POST (create), PUT (replace, idempotent), PATCH (partial update), DELETE (idempotent).
200 OK, 201 Created, 204 No Content, 301/302 redirects, 304 Not Modified, 400 Bad Request, 401 Unauthorized,
403 Forbidden, 404 Not Found, 429 Too Many Requests, 500 Internal Server Error, 503 Service Unavailable.

**44. How does DNS work?**
The resolver checks its caches; on a miss it asks a root server → TLD server (`.com`) → the domain's authoritative
server, which returns the record (A/AAAA for IPs, CNAME alias, MX mail). Answers are cached according to their TTL.

**45. What happens when you type google.com into the browser and press Enter?**
1. The browser parses the URL; HSTS may force HTTPS.
2. **DNS** lookup: browser cache → OS cache → resolver → (root → .com → authoritative) → IP address.
3. **TCP** connection (three-way handshake) to port 443 (or QUIC/UDP for HTTP/3).
4. **TLS** handshake: certificate verification, key agreement.
5. The browser sends an **HTTP GET** request; it may hit a CDN/edge, a load balancer and then web servers that call
   backend services.
6. The server responds (status, headers, HTML); possibly a redirect (e.g. to a country domain).
7. The browser **parses HTML**, builds the DOM, fetches CSS/JS/images (often from cache/CDN), builds the CSSOM,
   runs JavaScript, lays out and **paints** the page.
8. Connections are kept alive for subsequent requests.

**46. What is a socket?**
An endpoint for communication identified by IP + port (+ protocol). A TCP connection is identified by the 4-tuple
(src IP, src port, dst IP, dst port).

**47. Cookies vs sessions vs tokens (JWT)?**
Cookies store small data in the browser sent with every request. A server-side session stores state on the server
keyed by a session id cookie. A JWT is a signed, self-contained token — stateless to verify but hard to revoke early.

**48. What are REST and idempotency?**
REST: resources identified by URLs, manipulated with standard HTTP methods, stateless requests. An idempotent
operation has the same effect when repeated (PUT, DELETE) — important for safe retries.

**49. What is a load balancer vs reverse proxy?**
A reverse proxy sits in front of servers (TLS termination, caching, compression). A load balancer distributes requests
across servers; most L7 load balancers are reverse proxies.

---

## Databases

**50. What is an index and how does it work?**
A data structure (usually a B+ tree; sometimes a hash) that maps column values to row locations, turning full table
scans (O(n)) into O(log n) lookups and range scans. It costs extra storage and slows writes.

**51. Clustered vs non-clustered index?**
A clustered index defines the physical order of the rows (one per table, often the primary key). A non-clustered
(secondary) index stores keys plus pointers/primary keys to the rows. A covering index contains every column a query
needs, avoiding the table lookup.

**52. When does an index not help?**
Low-selectivity columns (boolean), functions on the column (`WHERE LOWER(name) = …`), leading wildcard `LIKE '%abc'`,
using a non-leftmost prefix of a composite index, tiny tables.

**53. What is a transaction? What is ACID?**
A unit of work that is all-or-nothing. **A**tomicity (all or nothing), **C**onsistency (constraints hold before and
after), **I**solation (concurrent transactions don't see each other's partial work), **D**urability (committed data
survives crashes — write-ahead log).

**54. Isolation levels and anomalies?**

| Level | Dirty read | Non-repeatable read | Phantom read |
|---|---|---|---|
| Read uncommitted | possible | possible | possible |
| Read committed | prevented | possible | possible |
| Repeatable read | prevented | prevented | possible (prevented in some engines) |
| Serializable | prevented | prevented | prevented |

Higher isolation = fewer anomalies, more locking/aborts. Many databases use MVCC (snapshots) instead of read locks.

**55. Normalization — 1NF, 2NF, 3NF?**
1NF: atomic values, no repeating groups. 2NF: 1NF + every non-key attribute depends on the whole key (no partial
dependency on part of a composite key). 3NF: 2NF + no transitive dependencies (non-key → non-key). Goal: avoid
update anomalies and redundancy.

**56. When do you denormalize?**
For read performance at scale: duplicating data to avoid expensive joins (e.g. storing author name in each post),
accepting more complex writes and possible inconsistency.

**57. Types of joins?**
INNER (matching rows), LEFT/RIGHT OUTER (all rows from one side + matches or NULLs), FULL OUTER, CROSS (Cartesian
product). Implementations: nested loop, hash join, sort-merge join.

**58. Optimistic vs pessimistic locking?**
Pessimistic: lock rows before modifying (`SELECT … FOR UPDATE`) — good under high contention. Optimistic: read a
version number, write only if it is unchanged; retry on conflict — good when conflicts are rare.

**59. What is the N+1 query problem?**
Fetching a list (1 query) and then issuing one query per item (N queries). Fix with a join, `IN (…)` batch query or eager loading.

**60. Primary key vs unique key vs foreign key?**
Primary key: unique, non-null row identifier (one per table). Unique key: enforces uniqueness, may allow NULL.
Foreign key: references a key in another table, enforcing referential integrity.

**61. What is a write-ahead log (WAL)?**
Changes are appended to a sequential log and flushed before the data pages are modified; after a crash the database
replays the log. It provides durability and enables replication.

---

## C++ specifics

**62. What is RAII?**
Resource Acquisition Is Initialization: tie a resource (memory, file, lock, socket) to an object's lifetime — acquire
in the constructor, release in the destructor. Exceptions and early returns can't leak (`std::lock_guard`,
`std::unique_ptr`, `std::fstream`).

**63. `unique_ptr` vs `shared_ptr` vs `weak_ptr`?**
`unique_ptr`: sole ownership, zero overhead, move-only. `shared_ptr`: shared ownership with an atomic reference count
(control block). `weak_ptr`: non-owning observer of a `shared_ptr` that breaks reference cycles; call `lock()` to use it.
Create them with `make_unique` / `make_shared`.

**64. What are move semantics?**
Rvalue references (`T&&`) let an object "steal" the resources of a temporary instead of copying (e.g. a vector's
buffer pointer). `std::move` is just a cast to an rvalue; the moved-from object is valid but unspecified.
Returning local objects by value is cheap (RVO / move).

**65. Rule of 3 / 5 / 0?**
If a class manages a resource and defines one of destructor, copy constructor or copy assignment, it probably needs
all three (rule of 3); add move constructor and move assignment (rule of 5). Best: use RAII members so you need none
(rule of 0).

**66. How do virtual functions work?**
Each polymorphic class has a vtable of function pointers; each object stores a hidden vptr to its class's vtable. A
virtual call loads the vptr and jumps through the table — dynamic dispatch, one indirection, and it prevents inlining.

**67. Why should a base class have a virtual destructor?**
Deleting a derived object through a base pointer without a virtual destructor is undefined behavior — typically the
derived destructor doesn't run and its resources leak.

**68. What is a pure virtual function?**
`virtual void f() = 0;` — makes the class abstract (it can't be instantiated); derived classes must override it.

**69. `struct` vs `class`?**
Only the default access: `struct` members and bases are public by default, `class` ones private.

**70. References vs pointers?**
A reference is an alias that must be initialized and can't be reseated or be null; a pointer is an object holding an
address that can be null, reassigned and do arithmetic. Use references for parameters that must exist; pointers for
optional or reseatable relationships.

**71. `const` usages?**
`const T& x` (read-only parameter, no copy), `void f() const` (doesn't modify the object), `const T* p` (pointee
const) vs `T* const p` (pointer const), `constexpr` (compile-time evaluation).

**72. STL container complexities?**

| Container | Access | Search | Insert / erase | Notes |
|---|---|---|---|---|
| `vector` | O(1) | O(n) | O(1) amortized at end, O(n) middle | Contiguous, cache friendly; reallocation invalidates iterators |
| `deque` | O(1) | O(n) | O(1) at both ends | Chunked storage |
| `list` | O(n) | O(n) | O(1) given an iterator | Stable iterators, poor cache behavior |
| `map` / `set` | – | O(log n) | O(log n) | Red-black tree, ordered, `lower_bound` |
| `unordered_map` / `unordered_set` | – | O(1) average, O(n) worst | O(1) average | Hash table; rehash invalidates iterators |
| `priority_queue` | top O(1) | – | push/pop O(log n) | Binary heap, max-heap by default |
| `stack` / `queue` | top/front O(1) | – | O(1) | Adapters over `deque` |

**73. `map` vs `unordered_map`?**
`map` keeps keys ordered (range queries, `lower_bound`), O(log n) guaranteed. `unordered_map` is O(1) average but
O(n) worst case (collisions; anti-hash tests in contests), no order, and needs a hash for custom keys.

**74. Iterator invalidation examples?**
`vector::push_back` may reallocate → all iterators/references invalid. Erasing from a vector invalidates iterators at and
after the point. `map`/`list` erase invalidates only the erased element's iterators. Use the iterator returned by `erase`.

**75. `new`/`delete` vs `malloc`/`free`?**
`new` allocates *and* calls the constructor and is type-safe; `delete` calls the destructor. `malloc`/`free` just
manage raw bytes. Never mix them; prefer containers and smart pointers over both.

**76. What is undefined behavior? Examples?**
Behavior the standard places no requirements on — the compiler may assume it never happens. Examples: out-of-bounds
access, signed integer overflow, use-after-free, data races, dereferencing null, reading uninitialized variables.

**77. Templates vs virtual functions for polymorphism?**
Templates: static (compile-time) polymorphism, zero runtime overhead, code bloat, longer compile times. Virtual functions:
dynamic polymorphism, runtime choice, small indirection cost.

**78. What does `inline` mean today? `static` in different places?**
`inline` mainly allows a definition in multiple translation units (ODR); inlining is the compiler's choice.
`static` on a global/function → internal linkage; on a local variable → persists across calls; on a class member →
shared by all instances.

---

## How to revise

- [ ] Read one section per day in the final two weeks; say each answer out loud in under a minute
- [ ] For each section, explain one item to a friend without notes
- [ ] Connect to experience: "In my project I used a thread pool / an index on … because …"
