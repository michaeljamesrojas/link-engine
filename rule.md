# 📜 Project Rules & Philosophy

## 🛠 Incremental Development
- **Smallest Possible Steps:** Never build large systems at once. Start with the absolute minimum (e.g., a `main` function that just returns 0).
- **Verify Every Step:** Every change must be verified (compiled and run) before moving to the next.
- **Game-Driven:** Only add features to the engine when the game specifically requires them.
- **No Overengineering:** Do not add abstractions until they are actually needed to simplify existing, working code.
- **Document Decisions:** Significant technical decisions or changes in direction must be recorded in `progress.md`.
- **Proactive Micro-Steps:** The LLM must always propose the next "very minor step" based on the current milestone and overall goals.
- **Granular Milestones:** The LLM should suggest breaking down existing milestones into more granular steps if they feel too broad.
- **Progress Before Commit:** Always update `progress.md` with the latest changes and decisions BEFORE performing a git commit.
- **Confirm Staged Changes:** Before performing a git commit, always ask the user if they have reviewed the staged changes and wait for their explicit confirmation.

## 📝 Progress Tracking
- **Maintain `progress.md`:** Update `progress.md` after every successful step. 
- **Bullet Points:** Use clear bullet points to describe exactly what was accomplished.
- **Verification:** Mark steps as verified once they have been seen working on the user's machine.

## 🤝 Collaboration
- **User Verification:** The user must confirm that each small milestone works before the next is attempted.
- **No Large Scopes:** If a task feels too big, break it down further.
- **Explain the Code:** After making code changes or proposing minor steps, the A.I. must always explain *why* those changes are needed. It must detail what the new code does, why it is there, and why specific parameters or functions were used, so the user can fully understand the implementation.
