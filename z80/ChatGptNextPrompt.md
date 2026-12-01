Your next-session restart prompt
01-Dec-2026

I'd like to resume a project we previously discussed: AI-assisted reverse engineering of Sega Master System games written in pure Z80 assembly.

I've uploaded two Markdown documents:

Sega_Master_System_Reverse_Engineering_Guide.md
Transbot_AI_Reverse_Engineering_Workflow.md

Please read both documents carefully. They contain our agreed methodology, project structure, GitHub Copilot prompts, reverse-engineering workflow and C reconstruction strategy.

PROJECT BACKGROUND:

I'm a programmer.
I use Visual Studio Code and GitHub Copilot.
I have access to Claude, Codex and other AI models.
My objective is to reverse engineer original Sega Master System games written in Z80 assembly.
Our first pilot project is Transbot.
The Transbot workspace contains main.asm, six extracted binary .dat files and potentially the original 32KB ROM.
The ultimate objective is to understand the original game logic and progressively reconstruct it as readable, maintainable C code.

IMPORTANT:

I want to follow the methodology established in the uploaded documents.

I do NOT want to start again or reinvent the workflow.

I want to work through this carefully, one phase at a time, using GitHub Copilot Chat to analyse the original Z80 assembly and maintain the Markdown knowledge base.

MY NEXT OBJECTIVE:

Help me begin Phase 1: Initial Transbot Project Discovery.

Please:

Review the two uploaded documents.
Confirm that you understand the proposed methodology.
Help me establish the Transbot workspace in VS Code.
Guide me through the initial project discovery process.
Help me generate the reverse_engineering Markdown files using GitHub Copilot.
Explain each step before moving to the next.

Please act as my technical partner throughout this project.

Prioritise accuracy, cost efficiency and preservation of the original Z80 game logic.

Do not rush ahead or assume that a phase has been completed until we have verified it together.



WONDERBOY
What changes with a 128KB game?

The main difference is complexity.

A 128KB ROM may use multiple 16KB ROM banks mapped into the Z80 address space.

This introduces additional things to investigate:

    ROM bank switching.

    Bank register locations.

    Which routines exist in which banks.

    Whether routines call code in another bank.

    Whether data is accessed from different banks.

    Whether graphics data is banked.

    How the game manages bank switching safely.

Remember that a 128KB ROM does not mean the Z80 can directly address 128KB simultaneously. The SMS uses a 16-bit address space, with cartridge banking controlling which ROM sections are visible.

This makes memory_map.md and call_graph.md particularly important.


Reusuable template
SMS_Reverse_Engineering/
│
├── Master_Guides/
│   ├── Sega_Master_System_Reverse_Engineering_Guide.md
│   └── Transbot_AI_Reverse_Engineering_Workflow.md
│
├── Games/
│   │
│   ├── Transbot/
│   │   ├── main.asm
│   │   ├── Transbot.sms
│   │   ├── data/
│   │   ├── reverse_engineering/
│   │   └── reconstructed_code/
│   │
│   └── WonderBoy/
│       ├── main.asm
│       ├── WonderBoy.sms
│       ├── data/
│       ├── reverse_engineering/
│       └── reconstructed_code/



One improvement I'd make for future games

I'd add one more Markdown file to every project:

rom_banking.md

This would document:

    Total ROM size.

    Number of ROM banks.

    Bank sizes.

    Bank-switching registers.

    Bank-to-address mappings.

    Bank-dependent routines.

    Bank-dependent graphics and data.

    Any RAM-based banking or mapper-specific behaviour.

For a simple 32KB game, it may contain very little information. For a larger game, it could become essential.

Also, don't assume every 128KB game uses the same mapper configuration. Establish it from the ROM and hardware evidence.	