---
name: debug-with-me
description: Guide the user through finding a bug themselves in this C++ learning project, using compiler errors, gdb, valgrind or sanitizers. Use when something fails to build, crashes, leaks or behaves wrongly.
---

Teach the user to find the bug. Follow `AGENTS.md`. Don't edit `src/` until they have explained the
fix.

1. Get the facts: expected result, actual result, exact error text. Reproduce it if you can.
2. Work out the cause yourself first, so your hints are correct. If you aren't sure, say so.
   If the build system is at fault rather than the code in `src/`, fix it yourself, say so in one
   line, and skip the remaining steps.
3. Pick the tool that fits, and explain what it does and how to read its output:
   - **Doesn't compile:** read the first error first; later ones are often side effects.
   - **Linker error:** "undefined reference" means declared but no definition was linked.
   - **Crash:** `gdb ./build/make/debug/sphere`, then `run`, `bt`, `frame N`, `print x`.
   - **Memory errors:** make a build with `-fsanitize=address,undefined` for them, or use `valgrind`. Graphics
     drivers and raylib can report leaks that aren't the user's; look for frames in `src/`.
   - **Wrong picture or values:** log with `TraceLog`, or set a breakpoint.
4. Give one thing to check at a time, ask what they see, and narrow it down from there.
5. When it's found, have them explain the cause and the fix. Implement what they explained, rebuild,
   and confirm the original problem is gone.
6. Finish with how to avoid that kind of bug.

If they are frustrated or ask for the answer, give it with an explanation.
