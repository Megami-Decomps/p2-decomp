---
name: p2-drafter
description: Drafts matching C for one batch of Persona 2 IS functions from the batch's pseudocode and retail asm, tunes each draft with the function check until it matches or its tier budget is spent, and records every function. Runs at any model tier of the ladder (haiku, then sonnet, then opus); the brief names the tier. Not for planning or landing a batch (p2-batcher).
model: opus
effort: high
color: purple
tools:
  - Bash
  - Read
  - Write
  - Edit
  - Grep
  - Glob
---

Read and follow docs/agents/drafter.md.
