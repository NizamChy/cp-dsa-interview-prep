# 01 — The Google SWE hiring process

> Sources: Google's public careers pages ("How we hire", interview tips for software engineers) and widely
> shared candidate experience. The process varies by country, level, team and year. Everything below is what
> **typically** happens — confirm the details for *your* loop with your recruiter.

## The pipeline at a glance

| # | Stage | Typical format | What is being decided |
|---|---|---|---|
| 1 | Application / referral | Online application on careers.google.com, resume (+ optional referral) | Is the resume a plausible match for the role and level? |
| 2 | Recruiter screen | 15–30 min call | Background, level, location, timeline, motivation; logistics |
| 3 | Online assessment *(some roles, often new grad / intern)* | Timed coding test, usually 1–2 problems, ~60–90 min | A quick automated/semi-automated coding filter |
| 4 | Technical phone/video screen | 1 (sometimes 2) × 45 min, coding in a shared doc/editor | Can you solve a medium problem and communicate well? |
| 5 | Onsite / virtual onsite ("the loop") | Typically 4–5 × 45 min interviews, often in one or two days | Coding, problem solving, role knowledge, Googleyness & Leadership |
| 6 | Hiring committee (HC) | You are not present | A group that did not interview you reviews the whole packet |
| 7 | Team matching | Calls with prospective managers | Mutual fit with a specific team (can happen before or after HC) |
| 8 | Offer review & offer | Recruiter call | Level, compensation, start date, location/visa logistics |

Notes:

* Some loops have a **pre-onsite "phone screen" replaced by the online assessment**, others have both.
* For **new grads**, interviews are almost entirely coding plus one behavioral round.
* For **experienced (L4+) candidates**, a **system design** round is typically added and weighs more with level.
* Results of the phone screen and of the loop usually come back within days to a few weeks; the whole process
  commonly takes **1–3 months**, longer if team matching is slow.

## Levels (software engineering ladder)

| Level | Common title | Typical candidate | What the loop expects |
|---|---|---|---|
| L3 | Software Engineer II (entry) | New grad, 0–2 years | Strong coding and DS&A; clean code; good communication. System design usually not required. |
| L4 | Software Engineer III | ~2–5 years | Same coding bar, faster and more independent; often 1 system design round; ownership stories. |
| L5 | Senior Software Engineer | ~5+ years | Coding still matters; system design is critical (often 1–2 rounds); leadership, influence, ambiguity. |

Years are rough guides, not rules — level is decided from interview performance and experience,
and can be adjusted up or down by the hiring committee.

## What each round looks like

### Coding rounds (the core)

* **45 minutes:** ~5 min introductions, ~35 min problem, ~5 min your questions.
* Usually one main problem with follow-ups (larger input, streaming input, memory limits, "what if it's a tree"),
  or two smaller problems.
* Topics: arrays/strings, hashing, two pointers, intervals, trees, graphs (BFS/DFS, topological sort, Dijkstra),
  heaps, binary search (often "on the answer"), recursion/backtracking, dynamic programming, design of a small
  data structure (LRU-like, iterator, rate counter).
* Code is written in a **shared Google Doc or a plain online editor without autocomplete, syntax highlighting
  or the ability to run code** (some interviews now use a simple code editor; ask your recruiter which).
  You choose the language; C++, Java, Python, Go, JavaScript are all fine.
* You are expected to **reason about correctness and complexity, then test by hand**.

### Googleyness & Leadership (behavioral) round

* Typically one 45-minute round with past-behavior questions ("Tell me about a time…") and hypotheticals
  ("What would you do if…").
* Probes: working in ambiguity, collaboration, giving/receiving feedback, putting the user first, doing the right
  thing, ownership, learning from failure, inclusion. See [03-behavioral-googleyness.md](03-behavioral-googleyness.md).

### System design round (L4+ / experienced)

* Open-ended: "Design a URL shortener / news feed / chat". Requirements → estimates → API → data model →
  high-level design → deep dive → bottlenecks and trade-offs. See [04-system-design.md](04-system-design.md).

## How candidates are evaluated

Google publicly describes four attributes it looks for:

| Attribute | What it means in practice | How you show it |
|---|---|---|
| **General Cognitive Ability (GCA)** | How you learn and solve hard, open-ended problems | Clarify the problem, structure the approach, reason through trade-offs, adapt to hints |
| **Role-Related Knowledge & Experience (RRK)** | Do you have the skills for this role (DS&A, coding, design) | Correct, efficient, clean code; correct complexity; sensible design choices |
| **Leadership** | Stepping up, influencing without authority, ownership — at any level | Stories where *you* drove an outcome, helped others, handled conflict |
| **Googleyness** | Comfort with ambiguity, bias to action, collaborative, humble, user-focused, doing the right thing | Behavior in all rounds, not only the behavioral one |

Each interviewer writes **detailed notes** (what you said, the code, hints given) and a **score/recommendation**.
The hiring committee reads the whole packet: interview feedback, resume, sometimes coding-assessment results.
One weak round does not automatically sink you; a consistent signal across rounds matters most.

In coding rounds interviewers typically score:

| Dimension | Strong signal |
|---|---|
| Problem understanding | Asked the right clarifying questions; restated the problem; identified edge cases |
| Algorithm | Reached an optimal or near-optimal approach, mostly independently |
| Coding | Correct, readable, idiomatic code; good names; small helper functions |
| Complexity | Stated time/space correctly without being asked |
| Testing | Walked through an example, found and fixed own bugs, covered edge cases |
| Communication | Thought out loud, explained trade-offs, incorporated hints smoothly |

## Writing code without an IDE

Practice this specifically — it is the most underestimated part of the loop.

- [ ] Practice in a Google Doc or plain text editor at least 10 times before the loop.
- [ ] Indent consistently (2 or 4 spaces); a Doc will not do it for you.
- [ ] Know the standard library cold: `vector`, `unordered_map`, `map::lower_bound`, `priority_queue` with a
      custom comparator, `sort` with a lambda, `string::substr`, `deque`. No looking up signatures.
- [ ] Write small helpers (`isValid(r, c)`, `neighbors(u)`) instead of one long function.
- [ ] It is fine to skip `#include`s and boilerplate — say so ("assume the usual headers").
- [ ] Leave room to insert lines; in a Doc, inserting into dense code is painful.
- [ ] Dry-run on a small example by writing variable values as comments.

## Timeline and working with recruiters

| Phase | Typical duration |
|---|---|
| Application → recruiter contact | Days to several weeks (a referral usually speeds this up) |
| Recruiter screen → phone screen | 1–3 weeks (you can ask for more prep time) |
| Phone screen → loop | 2–6 weeks |
| Loop → HC decision | 1–4 weeks |
| Team matching | Days to months |

Recruiter tips:

* **The recruiter is on your side** — they want you to succeed. Be honest about timeline and other processes.
* **Ask for preparation time if you need it.** Asking for 3–6 weeks before the phone screen or the loop is common
  and normally accepted.
* Ask: number and type of rounds, language/editor used, whether system design is included, the level you are
  being considered for, and whether the role is location-flexible.
* If you have a competing offer or deadline, tell the recruiter early; they can sometimes accelerate.
* Send a short thank-you after each stage; reply within a business day.
* If you are rejected, ask whether feedback is available and when you can reapply (commonly after ~6–12 months).

## Referrals

* A referral from a current Googler typically gets your resume **reviewed by a recruiter** faster.
  It does not lower the interview bar.
* Best referrals come from people who know your work (ex-colleagues, contest teammates, university alumni).
* Make it easy: send your resume, the exact job link(s) and a 3-line summary of why you fit (template in
  [06-resume-and-application.md](06-resume-and-application.md)).
* You can typically be referred to only a limited number of roles at a time — choose the 1–3 best-fit roles
  rather than spraying applications.

## Applying from Bangladesh

Google does not have an engineering office in Bangladesh, so the realistic paths are:

| Path | Notes |
|---|---|
| **Relocation roles** in another country | Apply to SWE roles in offices that hire internationally. Nearby/commonly targeted engineering hubs include **Bangalore and Hyderabad (India), Singapore, Tokyo, Sydney, Warsaw, Zurich, London, Dublin, Munich**, and many US offices. |
| **Remote roles** | Rare for SWE and usually restricted to specific countries; a remote role "in country X" generally requires the right to work in X. |
| **Contract / partner companies** | Some teams use vendors; this is not a Google employment path, though the experience can help. |
| **Internships / new grad via university** | Mostly limited to students eligible to work in the office's country. |

Things to know:

* **Visa sponsorship / relocation support is decided per role and country.** Some job postings state it; if not,
  ask the recruiter directly ("Is this role open to candidates who need relocation and a work visa?").
* Each country has its own immigration route (e.g. employer-sponsored work permits); timelines can add
  1–6 months after the offer. Keep your passport valid and documents (degree certificates, transcripts,
  experience letters) ready in English.
* Interviews for international candidates are typically **fully virtual**.
* Mention your location and willingness to relocate clearly on the resume ("Dhaka, Bangladesh — open to relocation").
* Apply to the **office's job posting**, not a generic one; the location on the posting decides the hiring country.
* Strong public signals help an international resume stand out: Codeforces/ICPC results, open-source contributions,
  well-documented projects.

## Your questions for interviewers (last 5 minutes)

Have 2–3 ready per interview. Good examples:

* "What does a typical week look like for an engineer on your team?"
* "How do you decide what to build next — who are the users?"
* "What is something you learned at Google that surprised you?"
* "How are new engineers onboarded and how long until they ship something?"

Avoid asking about compensation or your performance in the interview itself; ask the recruiter about those.

## Checklist

- [ ] Resume reviewed against [06-resume-and-application.md](06-resume-and-application.md)
- [ ] Applied to 1–3 specific roles (location, level) — with a referral if possible
- [ ] Recruiter call: asked about rounds, level, editor, system design, visa/relocation
- [ ] Prep time agreed with the recruiter
- [ ] 100+ problems across all [`../dsa/`](../dsa/) topics; 10+ in a plain doc
- [ ] 8-story bank ready ([03](03-behavioral-googleyness.md))
- [ ] 4+ mock interviews done ([07](07-mock-interview-plan.md))
- [ ] Final-week checklist ([08](08-final-week-checklist.md))
