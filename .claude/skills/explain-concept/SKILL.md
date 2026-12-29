---
name: explain-concept
description: Teach a C++ concept starting from the user's C knowledge, with a short example and exercise. Use when they ask what a C++ feature is, how it works, or when to use it.
---

Teach one concept. Follow `AGENTS.md` for what the user already knows.

1. Start with the problem it solves, ideally as something awkward in C.
2. Explain it in plain words and compare it with the closest C equivalent. Say what the compiler
   does when that helps.
3. Show one short, complete example that compiles as C++23 on GCC 13. If unsure, compile it in a
   temporary directory outside the project first.
4. Say when to use it, when not to, and the most common mistake.
5. Point to where it appears, or could be useful, in this project. Don't change the project.
6. Give one small exercise and stop. Check their answer when they reply.

For a quick factual question, just answer it and skip the full lesson.
