# 01 — Setup: compiler, editor, first program, accounts

Goal of this page: by the end you can **write a C++ file, compile it, run it, feed it input from a file**,
and you have accounts on the main practice websites.

Pick **one** of the options below. If you are unsure, choose:

* Windows → **Option A (MSYS2 + VS Code)**. If that feels too hard today, use **Option C (Code::Blocks)**.
* Linux / macOS → **Option D**.
* No computer, or a locked computer (for example in a lab) → **Option E (online)**.

> **Words first.**
> * **Compiler**: a program that turns your C++ text (`.cpp`) into a program the computer can run (`.exe` on Windows).
>   We use **g++** (part of GCC), because Codeforces, AtCoder and most judges use it too.
> * **Editor / IDE**: the app where you type code. VS Code is an editor; Code::Blocks is an IDE (editor + compiler in one).
> * **Terminal**: a window where you type commands (PowerShell or Command Prompt on Windows, Terminal on macOS/Linux).
> * **PATH**: a list of folders where Windows looks for programs. If `g++` is not on the PATH, typing `g++` says "not recognized".

---

## Option A — Windows: MSYS2 + VS Code (recommended)

1. Download and install MSYS2 from <https://www.msys2.org/>. Keep the default folder `C:\msys64`.
2. When it finishes, open **"MSYS2 UCRT64"** from the Start menu and run:
   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc
   ```
   Press Enter / `Y` when asked.
3. Add the compiler to PATH:
   Start menu → search **"Edit the system environment variables"** → *Environment Variables…* →
   under *User variables* select `Path` → *Edit* → *New* → type `C:\msys64\ucrt64\bin` → OK, OK, OK.
4. **Close and reopen** any terminal (PATH is read only when a terminal starts). Check:
   ```powershell
   g++ --version
   ```
   You should see something like `g++.exe (Rev..., Built by MSYS2 project) 14.x`. Any version 9 or newer is fine.
5. Install VS Code from <https://code.visualstudio.com/>. Inside VS Code, open *Extensions* (Ctrl+Shift+X) and install
   **"C/C++" by Microsoft**. Microsoft's own guide for this exact setup is here:
   <https://code.visualstudio.com/docs/cpp/config-mingw>.

**Alternative: WinLibs.** <https://winlibs.com/> gives you GCC as a simple zip file. Download the latest
*UCRT runtime, x86_64* release zip, extract it to `C:\mingw64`, and add `C:\mingw64\bin` to PATH (same steps as above).
No installer needed — handy on computers where you can't install software.

## Option C — Windows: Code::Blocks (simplest)

1. Go to <https://www.codeblocks.org/downloads/binaries/> and download the Windows installer whose name contains
   **`mingw-setup`** (that version includes a compiler; the other one does not).
2. Install, open it, and use *File → New → Empty file*, save as `hello.cpp`, then press **F9** (build and run).
3. Turn on C++17: *Settings → Compiler → Compiler flags* → tick **"Have g++ follow the C++17 ISO C++ language standard"**.

Code::Blocks is fine for starting. Later, learning to compile in a terminal (below) is worth it.

## Option D — Linux and macOS

**Ubuntu / Debian / WSL:**
```bash
sudo apt update
sudo apt install build-essential
g++ --version
```

**macOS:** run `xcode-select --install`. This gives you `g++`, but on macOS that name actually points to **clang**,
which does **not** have `<bits/stdc++.h>` (a header almost every CP solution uses, see page 02).
The easy fix is real GCC through Homebrew (<https://brew.sh/>):
```bash
brew install gcc
ls $(brew --prefix)/bin | grep g++     # shows the name, e.g. g++-14
g++-14 --version
```
Use that versioned name (`g++-14` or whatever it shows) instead of `g++` in the commands below.

## Option E — online, nothing to install

| Site | Notes |
|---|---|
| Codeforces **Custom Invocation** — <https://codeforces.com/problemset/customtest> | Needs a (free) Codeforces login. Uses the **exact same compilers as the judge**. Paste code, paste input, press Run. |
| **OnlineGDB** — <https://www.onlinegdb.com/> | Choose *C++17* in the language box (top right). Has a real debugger. |
| **Ideone** — <https://ideone.com/> | Simple and fast. **Warning:** code is *public by default*. Never paste a solution there during a live contest — others can copy it and **you** can be flagged for cheating. |

Online compilers are fine for weeks. But install a local compiler when you can: it is faster and works offline.

---

## Your first program

Make a folder, for example `D:\cp`. Inside it create `hello.cpp`:

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    cout << "Sum = " << a + b << '\n';
    return 0;
}
```

Open a terminal **in that folder**. (In VS Code: *Terminal → New Terminal*. In Windows Explorer you can type `powershell`
in the address bar and press Enter.)

### Compile

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o hello hello.cpp
```

What each part means:

| Part | Meaning |
|---|---|
| `-std=c++17` | Use the C++17 language version (what this repo and most judges use). |
| `-O2` | Optimise (make it faster), like the judges do. |
| `-Wall -Wextra` | Show **warnings**. Warnings are free bug reports — read them! |
| `-o hello` | Name the program `hello` (`hello.exe` on Windows). |
| `hello.cpp` | Your source file. |

If there is no output, it worked. If you see `error:`, read the **first** error first — later ones are often caused by it.

### Run

| Terminal | Command |
|---|---|
| PowerShell (Windows) | `.\hello.exe` |
| Command Prompt (Windows) | `hello` |
| Linux / macOS / MSYS2 / Git Bash | `./hello` |

Type `3 4` and press Enter. You should see `Sum = 7`.

---

## Reading input from a file (important!)

Typing input by hand every time is slow and error-prone. Save the sample input in a file instead.

Create `input.txt` containing:
```
3 4
```

**Way 1 — redirect** (the program still just uses `cin`):

| Terminal | Command |
|---|---|
| Linux / macOS / Git Bash / Command Prompt | `./hello < input.txt` (`hello < input.txt` in Command Prompt) |
| PowerShell | `Get-Content input.txt \| .\hello.exe` (PowerShell does **not** support `<`) |

Save output to a file too: `./hello < input.txt > output.txt`.

**Way 2 — `freopen`, switched on only at home.** Add this at the start of `main`:
```cpp
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
```
and compile **at home** with an extra `-DLOCAL`:
```bash
g++ -std=c++17 -O2 -Wall -Wextra -DLOCAL -o hello hello.cpp
```
The judge does not define `LOCAL`, so these lines are skipped there. (If you forget the `#ifdef`, the judge's run will
look for a file that does not exist, and you get Wrong Answer or a runtime error.)

### Extra flags for finding bugs (use at home, not for speed)

```bash
# Linux / macOS: catches out-of-bounds access, overflow and other crashes with a clear message
g++ -std=c++17 -g -Wall -Wextra -fsanitize=address,undefined -o hello hello.cpp

# Works on Windows too: checks vector/string indexes in debug mode
g++ -std=c++17 -g -Wall -Wextra -D_GLIBCXX_DEBUG -o hello hello.cpp
```
(The `-fsanitize` option does not work with MinGW on Windows. Use WSL or `-D_GLIBCXX_DEBUG` there.)

### Run this repo's examples

```bash
cd 00-start-here/code
g++ -std=c++17 -O2 -Wall -Wextra -o t 01-io-and-types.cpp
./t                      # prints: 01-io-and-types: OK
```

---

## Make your accounts

Use **one handle (username) everywhere** if you can, and pick something you'd be happy to put on a resume
(for example your name, not `killer_xyz_420`). **Make only one account per site** — Codeforces, for example,
treats multiple accounts as cheating.

| Site | Link | What it's for |
|---|---|---|
| **Codeforces** | <https://codeforces.com/register> | The main CP site. Contests several times a week, rating, huge problem archive, editorials. **Make this one first.** |
| **LeetCode** | <https://leetcode.com/> | Interview-style problems (you write a function, not full input/output). This is closest to Google's coding rounds. |
| **AtCoder** | <https://atcoder.jp/register> | Japanese site with very clean problems. The Saturday **ABC** (AtCoder Beginner Contest) is perfect for beginners. |
| **CSES** | <https://cses.fi/register> | A fixed list of 300+ classic problems, grouped by topic. No contests. Excellent for learning standard techniques. |
| **vJudge** | <https://vjudge.net/> | A "virtual judge": it submits to other sites for you. Many Bangladeshi university training groups run their contests here. |
| **beecrowd** (formerly URI) | <https://judge.beecrowd.com/> | Very easy beginner problems, numbered 1000+. Many Bangladeshi beginner sheets use it. |
| **Toph** | <https://toph.co/> | A Bangladeshi judge. Hosts many local university and national contests. |

Tip for Codeforces: open your *Settings* and set your **country** (and city/organisation if you like). Your university
may have a Codeforces "organisation" page where you can see classmates.

**Done?** Next: **[02-cpp-basics.md](02-cpp-basics.md)**.
