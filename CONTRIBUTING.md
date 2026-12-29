# Contributing to Bloodle

For a bug report, include your OS, `blood --version`, the command you ran, what you expected and what happened. For extraction problems, share a public URL or a small HTML example you can redistribute. Remove personal addresses, credentials and private links. [Report security issues privately](SECURITY.md).

## Test a change

Follow the [build instructions](README.md#build-from-source), then run these commands from the repository root:

```sh
blood check
blood test
blood lint
blood build -o bloodle
printf '# Test note\n\nA **short** paragraph.\n' | ./bloodle convert - -o test-note.epub
```

Open the EPUB and check the title and formatting. Pick a fresh filename each time. The tests don't need a Kindle or email credentials. Use `convert` for previews: `send` submits a real message without a compose window.

## Send a pull request

Keep each change focused. Describe the user-visible result and how you checked it. Add a regression test near the relevant code for a bug fix. Use small synthetic examples instead of full articles or personal documents.

- `main.blood` parses commands and builds EPUBs.
- `article.blood` extracts articles using the libxml2 bridge in `html.c`.
- `setup.blood` handles CLI prompts. `delivery.blood` handles Apple Mail and SMTP.
- `prefs/` shares settings and validation across the CLI and the Blood UI app in `desktop/`.

Contributions are welcome under the project's [MIT License](LICENSE).
