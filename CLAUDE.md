@AGENTS.md

## Claude Code

- The five subagents in `.claude/agents/` load automatically. Delegate phase-specific work to the matching one.
- Subagents can't talk to each other. Relay the "impacts on other phases" part of each report to the affected phase's agent.
- To plan across phases, start with `claude --agent project-manager`, so it can delegate to the others directly.
