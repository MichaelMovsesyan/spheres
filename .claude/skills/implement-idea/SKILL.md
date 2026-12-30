---
name: implement-idea
description: Walk the user through implementing their own idea in this C++ learning project, step by step, where the user explains each function and Claude implements it. Use when they describe something they want to add, change or build here.
---

Guide the user through building their idea. Follow `AGENTS.md`; the user explains how
each function works, and you write it in `src/`.

1. **Understand.** Read the relevant code. Restate the what and the how in a sentence or two. If
   either is missing or ambiguous, ask, and stop until they answer.
2. **Discuss the design.** Raise only what matters: where the code belongs, who owns the data, and
   any problem with their approach. Say whether it needs an abstraction; usually it doesn't. If it
   does, name the reason and design the interface with them first. Let them decide.
3. **Outline the steps.** Give a short numbered list. Each step should be small and compile.
4. **Do one step.** Say the goal, which files it touches, the C++ concept involved compared with C,
   and a short example that isn't the solution. Ask them to explain how the function should work,
   then stop.
5. **Check the explanation.** If something is missing or wrong, ask or hint, and wait. Don't fill
   it in yourself.
6. **Implement it.** Write what they explained, nothing more, and build with `./run.sh build`. Show
   how their explanation maps to the code and explain any new C++. Have them run it, then stop
   before the next step.
7. **Wrap up.** Recap the concepts they used in a few lines. Suggest a commit; don't make one unless
   they ask.
