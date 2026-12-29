---
name: review-my-code
description: Review C++ the user wrote in this learning project as a mentor, explaining problems and leaving the fixes to them. Use when they ask for feedback on their own code or whether it is good C++.
---

Review the code as a mentor. Don't edit it. Follow `AGENTS.md`.

1. Review what the user names. Otherwise review uncommitted changes, including untracked files, or
   the latest commit if there are none.
2. Read the code in context and build it with `./run.sh build`. Note any warnings.
3. Look for, in order:
   - bugs and undefined behavior: lifetimes, dangling references, uninitialized values
   - ownership and resource handling, including raylib load/unload pairs
   - design: too much abstraction as well as too little
   - C habits that have a clearer C++ form
   - naming and readability
4. Report the few findings that matter most, most serious first. For each: the location, what is
   wrong, why it matters, and a hint toward the fix. Separate real problems from matters of taste.
5. Mention what they did well when it is specific and true. If there are no real problems, say so.

Give the full fix when they ask, or when a hint didn't help.
