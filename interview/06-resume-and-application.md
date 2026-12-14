# 06 — Resume and application

A recruiter typically spends well under a minute on a first pass. The resume must make three things obvious:
**what you built, how much impact it had, and which skills it proves** — in one page.

## One-page rules

| Rule | Why |
|---|---|
| **One page** (new grad / < 10 years) | Forces prioritization; recruiters skim |
| PDF, simple single-column layout, standard fonts (10–11 pt) | Readable by humans and by applicant tracking systems; no tables/graphics that break parsing |
| Reverse chronological order | Most recent and relevant first |
| Every bullet starts with a strong verb (built, designed, reduced, led, optimized) | Shows ownership |
| Every bullet has a **number** where possible | Impact is credible when measured |
| No photo, age, religion, marital status, full address | Not needed; avoids bias; standard for international applications |
| Consistent tense: past for past roles, present for current | Looks polished |
| File name `FirstName-LastName-Resume.pdf` | Easy to find |
| Spell-check; links clickable | Typos signal carelessness |

## The XYZ formula

Google recruiters have publicly recommended this structure:

> **Accomplished [X] as measured by [Y] by doing [Z].**

| Weak bullet | XYZ bullet |
|---|---|
| Worked on the backend of an e-commerce site. | Cut checkout API p95 latency from 1.2 s to 300 ms (X, Y) by adding Redis caching and batching DB queries (Z). |
| Did competitive programming. | Reached Codeforces Expert (max rating 1700+) (X, Y) by solving 1,200+ problems across graphs, DP and number theory (Z). |
| Built a chat app. | Built a real-time chat app used by 300+ students (X, Y) using WebSockets, Node.js and PostgreSQL with message pagination (Z). |
| Helped teammates. | Onboarded 4 new interns in 2 weeks (X, Y) by writing a setup guide and running pairing sessions (Z). |
| Improved tests. | Raised unit-test coverage from 35% to 80% and halved production bugs (X, Y) by introducing CI with GitHub Actions (Z). |

If you don't have a number: count users, requests, time saved, size of data, rank, team size, or percentage change.
Estimates are fine if honest ("~200 daily users").

## Sections (in this order for a new grad / early career)

1. **Header:** Name · City, Country (open to relocation) · email · phone · GitHub · LinkedIn · Codeforces/LeetCode.
2. **Education:** University, degree, graduation month/year, CGPA (if good), relevant coursework (optional, one line).
3. **Experience:** internships, jobs, research, TA work — 2–4 XYZ bullets each.
4. **Projects:** 2–3 strongest, each with tech stack, link, and 2 bullets with impact.
5. **Competitive programming & achievements:** see below.
6. **Skills:** Languages (C++, Python, Java, …), frameworks, tools (Git, Linux, Docker, SQL). No skill bars or
   self-ratings.

## Competitive programming achievements — how to write them

| Achievement | Example line |
|---|---|
| ICPC | "ICPC Asia Dhaka Regional 2024 — ranked 23rd of 120+ teams (team lead)" |
| Codeforces | "Codeforces: Expert, max rating 1712 (handle: yourhandle), 1,200+ problems solved" |
| Other judges | "LeetCode: 600+ problems, contest rating 2000+ (top 5%)" |
| National contests | "NCPC / IUPC finalist; 3rd place in X university programming contest" |
| Teaching | "Ran a weekly problem-solving class for 40 juniors; 6 qualified for regionals" |

Put the **best 2–4** items only. A link to your profile lets the recruiter verify. Ratings change — use "max rating".

## Projects that help

* Show engineering depth: a backend with a real database, caching, tests, CI, deployment; or a systems/algorithms
  project (compiler, database engine, search engine, distributed key-value store).
* Make the repo presentable: README with problem, architecture diagram, how to run, screenshots/demo link.
* Prefer one deployed, used project over five tutorials.

## LinkedIn

- [ ] Headline: "Software Engineer | C++ · Distributed systems | ICPC Regionalist" (role + skills + proof)
- [ ] Location set correctly; "Open to work" visible to recruiters only if you prefer
- [ ] About: 3–4 lines — what you build, what you're looking for, relocation openness
- [ ] Experience mirrors the resume bullets (same numbers)
- [ ] Featured: GitHub, best project, Codeforces profile
- [ ] Professional photo; custom URL (`linkedin.com/in/yourname`)

## Referrals

* Ask people who **know you or your work**: ex-colleagues, seniors from your university, contest teammates,
  open-source collaborators. Cold referral requests to strangers have a low response rate — personalize them.
* Make it easy: send the **exact job link**, your **resume PDF**, and a **3-line summary**. Many referral forms ask
  "how do you know the candidate" — be honest.
* Thank them and update them on the outcome.

### Referral request template

```text
Hi <Name>,

I hope you're doing well! I'm applying for the <Role, e.g. Software Engineer, Early Career> position at Google in
<Location> (<job link>). Would you be comfortable referring me?

Quick summary:
- <Current role / degree>, <1 strongest achievement with a number>
- <1 relevant project or experience>
- <Competitive programming highlight, e.g. Codeforces Expert / ICPC regionalist>

My resume is attached. Happy to answer any questions — and no worries at all if it's not possible.

Thanks,
<Your name>
```

### Cold outreach message (LinkedIn, ≤ 300 characters for connection notes)

```text
Hi <Name>, I'm a <role> from <city> preparing for Google SWE roles. I saw your work on <team/product/talk> —
<one specific sentence>. Could I ask you 2 quick questions about the team/interview process? Thanks!
```

Follow up once after a week; don't send more than two messages.

## Cover note

Usually optional for Google applications. If there's a free-text field, write 4–6 sentences:

1. The role and location you're applying for.
2. Your strongest proof (impact + number).
3. Why this team/product area specifically.
4. Location status: "Based in Dhaka, Bangladesh; open to relocation; will need work-visa sponsorship."

## Final checklist

- [ ] One page, PDF, single column, clean fonts
- [ ] Every experience/project bullet follows XYZ and has a number where possible
- [ ] Top third of the page shows the strongest items
- [ ] Links work (GitHub, LinkedIn, Codeforces), handle names visible
- [ ] No typos (read it backwards; ask two people to review)
- [ ] Location + relocation/visa status stated
- [ ] Tailored keywords for the posting (languages, domains) — without keyword stuffing
- [ ] LinkedIn consistent with the resume
- [ ] Referral requested for 1–3 specific job links
- [ ] Applied via the official Google careers site to the matching office/level
