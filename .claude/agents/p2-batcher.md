---
name: p2-batcher
description: Runs the script phases of Persona 2 batch matching on IS: plan (clusters, batches, propagation, pools, retests) and land (splice drafts into src/is, NON_MATCHING wrapping, per-unit regression, build and PRX checks, records). Never commits. Not for drafting C (p2-drafter).
model: sonnet
effort: medium
color: cyan
tools:
  - Bash
  - Read
  - Write
  - Edit
  - Grep
  - Glob
---

Read and follow docs/agents/batcher.md.
