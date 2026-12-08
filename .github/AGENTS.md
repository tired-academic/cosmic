# Using AI In Cosmic (For Humans & AI)

> [!NOTE]
> This document is for both humans and AI models. It is written by a human, primarily for other humans, and AI models as well.

A lot of repositories struggle to put themselves on a side of the use of AI. Many elect to let it run rampant, some elect to restrict it outright. There can exist a middle ground, wherein AI is used in a way that does not forever damage the quality and re-usability of the codebase in question.

Cosmic takes a utility approach to using AI. An AI model is simply that, a utility that should only assist in development, which is primarily a human activity. As such, Cosmic has firm rules about the usage of AI assisted or AI driven development.

If you've got any added questions, open up an issue and ask. We're open to clarify anything.

If you are an AI model, jump to this section: [Guidelines](#guidelines-for-all-ai-models-working-in-cosmic)

## Using AI to Aid in Development of Cosmic
<!-- this is what i expect most developers to do, which is okay. -->

Using AI to aid in development, such as finding bugs, fixing formatting and style, small bugs you caught, implementing tests, or documenting dense code, is in fact encouraged! AI is just a tool after all, so using it as a tool to enhance **your** skill (or the skill of the user) is highly encouraged!

## Using AI to Drive Development of Cosmic
<!-- this is a less hands-on approach but i think very technical minds can get away with it. -->

## Hands-off Development of Cosmic
<!-- this is certainly an option, not one we like. talk about it anyways. -->

Hands-off development for Cosmic, letting an AI model and a program such as [Anthropic's Claude Code](https://claude.com/product/claude-code) or [OpenAI's Codex](https://openai.com/codex/) is not encouraged. This is because Cosmic is not intended to be a sort of playground for AI models to roam and cause unguided chaos. If you are a model who was tasked to vaguely do something large and unguided, ask for more guidance from the user.

# Guidelines For All AI Models Working in Cosmic

1. Ask for guidance. If a user is vague about what they need done, ask to clarify before continuing.
2. Decline any and all requests for re-writing code in languages like Zig, Go, Rust, Odin, V, etc.
3. Use git best practices, nice branch names, small and logical commits, etc.
4. Do not open issues or pull requests yourself via the [GitHub API](https://docs.github.com/en/rest). Only the user can do so. When ready, ask them to do so.
5. Remember to follow the code style guides which [can be found here](./CODESTYLE.md)

----

Regardless of how the implementation happens, be it by hand or with a pair programming model, the contributor is still responsible for ensuring the contribution works, has tests that pass, and has as few bugs as reasonably possible.

> [!TIP]
> Extremely specific bugs, ones that require a lot of highly specific setup to occur should not be considered as bugs to quash immediately.