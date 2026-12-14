# 06 — FAQ: honest answers to beginner questions

These are the questions almost every beginner asks. The answers try to be honest, not motivational posters.

**Contents**
[Getting started](#getting-started) ·
[Language](#language) ·
[Practice](#practice) ·
[Being stuck](#being-stuck) ·
[Contests and rating](#contests-and-rating) ·
[Google and jobs](#google-and-jobs) ·
[Motivation and life](#motivation-and-life)

---

## Getting started

### 1. I have never programmed. Can I start with this repo?
Yes, but go slowly. Read [02-cpp-basics.md](02-cpp-basics.md) and run every file in [`code/`](code/).
If something there feels like a foreign language, first do a gentle C++ course such as
<https://www.learncpp.com/> (chapters 1–8) or the beginner problems on beecrowd, then come back.

### 2. How much math do I need?
For starting: school math — arithmetic, percentages, even/odd, divisibility, basic algebra.
Later you'll pick up a little number theory (gcd, primes, modulo) and counting (combinations).
You learn these *while* solving problems; you don't need to study math first.

### 3. Do I need a powerful computer?
No. Any laptop that runs a browser can compile C++. Even a phone + an online compiler works for the first weeks
(not ideal, but possible).

### 4. How many hours a day should I spend?
1–3 focused hours a day is great. The [roadmap](../roadmap/README.md) assumes ~3 h on weekdays and ~6 h on weekends.
If you are a student with exams, 1 hour a day for a year beats 8 hours a day for 3 weeks followed by burnout.

### 5. What exactly is the difference between CP and "LeetCode"?
CP (Codeforces, AtCoder): full programs, read input/print output, tricky math and algorithms, timed contests with ratings.
LeetCode: you write one function, problems are closer to real interviews, focus on standard patterns.
Same foundation (DSA), different style. See [README](README.md#2-how-these-three-fit-together).

## Language

### 6. Which language should I use?
For CP: **C++**. It is fast, every judge supports it, and nearly every tutorial and editorial uses it.
For interviews: **whatever language you know best**. Interviewers care about your thinking and clean code, not the language.

### 7. C++ vs Python vs Java for a Google interview?
All are accepted (also Go, JavaScript, and others). Honest trade-offs:

| | C++ | Python | Java |
|---|---|---|---|
| Speed of writing | medium | **fastest**, short code | slowest, most typing |
| Speed of running (CP) | **fastest** | slow — can TLE on Codeforces | fast enough |
| Interview risk | easy to make memory/index bugs | very few | verbose, but clear |
| CP resources | **most** | some | some |

A common, sensible path: **C++ for CP and learning DSA**, and later either stay with C++ for interviews or switch to
Python if you find it faster to write. Don't switch languages every month — pick one and get fluent.

### 8. Is it bad to use `#include <bits/stdc++.h>` and `using namespace std;`?
In contests, no — everybody does. In real software they're considered bad habits (slow compile, name clashes).
In an interview it's fine to use them; just mention you know why production code avoids them.

### 9. Should I learn C first, then C++?
No need. Learn the C++ subset in [02-cpp-basics.md](02-cpp-basics.md) directly. `vector` and `string` are much
easier than C arrays and `char*`.

## Practice

### 10. How many problems should I solve before applying to Google?
There is no magic number. A rough, honest picture: people who pass usually have solved **300–600 well-chosen
problems** across all the main patterns, and can solve an unseen LeetCode Medium in ~25 minutes **while explaining it**.
200 problems understood deeply beats 1000 problems copied. The exit criteria in the [roadmap](../roadmap/README.md) are a
better target than a count.

### 11. Should I solve problems by topic or randomly?
Both. **By topic** when you learn something new (that's how [`dsa/`](../dsa/) is organised).
**Random/mixed** later, because in a contest or interview nobody tells you the topic — recognising it is half the work.

### 12. Easy problems feel too easy. Can I skip them?
If you solve them in under 10 minutes each, *with* AC on the first try, yes — move to the next stage.
If you often get WA from silly mistakes (overflow, off-by-one), you're not done with easy problems yet.

### 13. Should I re-solve problems I already solved?
Yes, the ones you **needed help** on. Re-solve after 3 days and after 7 days, from scratch, without looking.
This "spaced repetition" is how ideas move into long-term memory.

### 14. How do I keep notes?
One line per problem: *link → key idea → my mistake*. For example:
"CSES 1094 → raise each element to the running max → used `int`, overflowed".
Re-read your notes every week.

### 15. Is it OK to look at other people's code?
After you tried honestly — yes, it's one of the best ways to learn. Read, understand, close it, then write your own.
Copy-pasting and submitting teaches nothing (and during a live contest it is cheating).

### 16. What about using AI tools like ChatGPT/Copilot/Claude?
For **learning** after you tried (explain this editorial, why is my code wrong, what's an edge case I missed) they can
be very helpful. For **solving** the problem for you, they rob you of the practice — and in an interview you'll be alone.
**Never** use them in rated contests: Codeforces rules restrict AI use in rated rounds, and breaking contest rules
can get your account banned. Check each site's current rules.

## Being stuck

### 17. I'm stuck on a problem for hours. What now?
A simple timer rule:
* **0–20 min:** think, solve small cases by hand, write the brute force.
* **20–40 min:** go through the "When you are stuck" list in [04-problem-solving-method.md](04-problem-solving-method.md#when-you-are-stuck).
* **~40 min (easy) / ~60–90 min (harder):** read **one hint** (editorial's first lines, or the hint in the problem list).
* Still nothing after another 15–20 min: read the solution idea, then code it yourself.

Hours of staring at a wall are not productive. Short struggle + learning the idea + re-solving later **is**.

### 18. My code works on the sample but gets Wrong Answer. Why?
The sample is a tiny test. Common reasons: overflow (`int` instead of `long long`), an edge case (n = 1, all equal,
max values), not resetting between test cases, wrong output format. Follow the checklist in
[03-how-online-judges-work.md](03-how-online-judges-work.md#6-how-to-debug-a-wrong-answer), and try a stress test.

### 19. I understand the editorial but can't come up with such ideas myself. Is something wrong with me?
No. This is normal for months. Ideas come from a library of patterns in your head, and that library grows with every
problem you upsolve. Write down "the idea I missed" each time — you'll notice the same ideas coming back.

### 20. I forget things I learned last month.
Everyone does. That's why re-solving (Q13) and notes (Q14) matter. Also, ideas you *use* in contests stay;
ideas you only *read* fade.

## Contests and rating

### 21. When should I start doing live contests?
After ~20–30 easy problems — around week 2. Your first rating will be low; that's fine. Contests teach you speed,
pressure, and reading statements carefully. Good beginner contests: **Codeforces Div. 4 / Div. 3**, **AtCoder Beginner
Contest (ABC)** on Saturdays, **CodeChef Starters**.

### 22. My rating went down. Should I stop doing contests?
No. Rating goes up and down for everyone. Look at the trend over 2–3 months, not one contest.
If a bad contest ruins your week, do **virtual contests** for a while (no rating change, same practice).

### 23. What rating do I need for Google?
**None.** Google does not ask for a Codeforces rating, and most Google engineers don't have one.
A rating is a *signal of skill* and a resume bonus — a Codeforces **Specialist (1400+)** or **Expert (1600+)** shows
solid problem solving, and it's a useful self-check: around 1400–1600 the interview algorithms usually feel comfortable.
But the interview itself tests communication and clean code too, which rating doesn't measure.

### 24. How long does it take to reach 1400 / 1600 on Codeforces?
Very different for different people. With steady practice (1–3 h a day + 1 contest a week), many people reach
1400 within 6–12 months and 1600 within 1–2 years. Some faster, some slower. It's not a race.

### 25. Should I participate in ICPC / NCPC?
If you are a university student, **yes, if you can**. Team contests are fun, you learn a lot from teammates, and an
ICPC regional (e.g. the ICPC Dhaka Regional) result is respected on a resume. It is not required for Google, though.

## Google and jobs

### 26. Is CP needed to get into Google?
**No.** Many Google engineers never did CP. What is needed is solid DSA, clean coding, communication, and for some roles
system design. CP is one great way to build the first two. Interview-style practice ([`dsa/`](../dsa/) +
mock interviews) is the more direct path.

### 27. Do I need a CS degree?
Not strictly. Google's job posts usually ask for a "Bachelor's degree **or equivalent practical experience**".
Honestly, a CS (or related) degree makes the resume screen easier, especially for a first job and for work visas
abroad (many visa rules look at degrees). Without one, strong projects, open-source work, or a good contest record
help a lot.

### 28. I'm in Bangladesh. Can I work for Google?
People from Bangladesh do work at Google — mostly in offices abroad (for example in Asia, Europe or North America),
since Google doesn't have a large engineering office in Bangladesh as far as we know. That usually means applying to a
specific office and needing a work visa. Some roles allow relocation support; it depends on the role and country.
Check current openings at <https://www.google.com/about/careers/applications/>. Many people also first build experience
at a strong local or remote company, then apply.

### 29. How does the Google hiring process look?
Roughly: resume screen → (sometimes an online assessment) → a phone/video technical screen → several interviews
("onsite", often virtual): mostly coding, plus a behavioral/"Googleyness" round, plus system design for more senior
levels → hiring committee → team matching → offer. Details change; read
[`interview/01-google-hiring-process.md`](../interview/01-google-hiring-process.md) and Google's own page
<https://www.google.com/about/careers/applications/how-we-hire/>.

### 30. Are Google Code Jam / Kick Start still a way in?
No — Google ended **Code Jam, Kick Start and Hash Code in 2023**. Some old guides still mention them. Today the normal
path is applying (ideally with a referral) and passing the interviews.

### 31. When should I apply?
When you meet the roadmap's Phase 3 exit criteria — not when you feel "100% ready" (nobody does).
If you're rejected, Google lets you re-apply later (commonly after 6–12 months). Many engineers got in on their
second or third attempt.

### 32. Do referrals matter?
They help your resume get **looked at** — they don't help you pass the interviews. Ask people you actually know
(alumni, seniors, contest friends). A short, polite message with your resume and the job link works best.

### 33. Should I also prepare for other companies?
Yes. The same preparation works for most big tech companies and many startups. Applying to several companies also gives
you real interview practice before the one you want most.

## Motivation and life

### 34. How do I stay consistent?
* Fix a **time** (e.g. 9–10 PM daily), not just a goal.
* Make it small enough to never skip: "at least one problem a day, even an easy one".
* Track streaks — a calendar with ticks works.
* Practise with a friend or a university group (many Bangladeshi universities have CP clubs and vJudge contests).
* Expect bad weeks. Missing one day is fine; missing two in a row is how habits die.

### 35. Everyone around me seems faster. Should I give up?
Many of them started earlier. Compare with yourself 3 months ago. Steady people who keep going for 1–2 years usually
end up far ahead of talented people who quit.

### 36. I'm a 3rd/4th-year student and only starting now. Is it too late?
No. 6–12 months of focused interview prep is enough for many people to pass big-tech interviews. You might not become
a top competitive programmer, but you don't need to — see Q23 and Q26.

### 37. Should I do CP or build projects / do development?
Both matter for a job. DSA gets you through interviews; projects and internships show you can build real software and
fill your resume. A good balance for students: most effort on DSA, plus 1–2 solid projects you can talk about in depth.

### 38. I feel burned out.
Take 2–3 days completely off. Then come back with a lighter schedule, easier problems, or a fun virtual contest with
friends. Sleep and exercise genuinely improve problem solving — they're not wasted time.

---

Back to [Start here](README.md) · On to the [roadmap](../roadmap/README.md) · More learning material in [`resources/`](../resources/).
