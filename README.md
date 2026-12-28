# Bloodle

Turn a web article or Markdown note into an EPUB on your own machine. Bloodle is a command-line tool written in [Blood](https://blood-lang.org/). Markdown works offline. Web articles are fetched directly, with no conversion service or account.

## Build

Install Blood 0.0.26. URL conversion uses `curl` and a small C bridge to the system HTML parser, libxml2.

- Apple Silicon macOS 15+: install Xcode Command Line Tools and run `export CPATH="$(xcrun --show-sdk-path)/usr/include/libxml2"` before building or testing.
- Linux: install Clang 16+, curl and the libxml2 development headers (`libxml2-dev` on Debian).

From this directory:

```sh
blood check
blood test
blood build -o bloodle
```

## Convert an article

```sh
./bloodle convert 'https://lucumr.pocoo.org/2026/12/27/endings-and-beginnings/' -o article.epub
```

Use a public HTTP or HTTPS link to a UTF-8 HTML page. Bloodle looks for an article or main region, then falls back to the area around the headline or the page body. It keeps web links, adds second-level headings to the table of contents and includes a link to the original. Author and publication date come from page metadata when available.

Extraction is best effort. Bloodle doesn't run JavaScript, use browser logins or download images. Images become their alt text. Only share the resulting EPUB if the source URL, including any query parameters, is safe to share.

## Convert a note

```sh
./bloodle convert README.md -o guide.epub
printf 'One **small** note.\n' | ./bloodle convert - -o note.epub --title 'Weekend reading'
```

Use `-` for standard input or output. Supply UTF-8 Markdown. Bloodle uses a leading `# Heading` as the book title or falls back to `Untitled`. `--title` overrides it. Choose a new output path: Bloodle refuses to overwrite an existing file.

This first version makes a single English-language chapter. It supports lists, tables, code blocks and web links. Use absolute links: other files are not bundled. Raw HTML appears as text. Notes containing images are rejected until embedding is supported.

## Send directly to Kindle

`send` uses Apple Mail on macOS and SMTP on Linux. To skip email entirely, use `convert` and upload the result to [Send to Kindle](https://www.amazon.com/sendtokindle).

In Amazon's **Manage Your Content and Devices → Preferences → Personal Document Settings**, find your Send to Kindle address and add your sender address to the approved email list. Then run:

```sh
./bloodle init
```

Enter your Kindle address and follow the prompts. On a Mac with Mail already configured, press Enter to use Apple Mail and its default sender. Answer `y` to send a small welcome book, or press Enter to skip it. Setup saves your settings before the optional test, so a failed test won't erase them.

Run `./bloodle init` again to edit your answers. Settings live in `~/.config/bloodle/config.json` (or `$XDG_CONFIG_HOME/bloodle/config.json`). Bloodle never saves passwords there. `--via` overrides your delivery choice for one command. `BLOODLE_KINDLE`, `BLOODLE_FROM`, `BLOODLE_SMTP_URL` and `BLOODLE_SMTP_USER` override saved values without changing the file.

### Apple Mail (macOS default)

Open Mail and make sure you can send from your approved address. If you use Gmail, add your Google account in Mail first. Bloodle needs no app password or SMTP settings. You can select a specific sender during setup.

```sh
./bloodle send 'https://lucumr.pocoo.org/2026/12/27/endings-and-beginnings/'
./bloodle send README.md --via mail
printf 'Read **later**.\n' | ./bloodle send - --title 'Reminder'
./bloodle send article.epub
```

Each command sends one message without a compose preview. On first use, allow your terminal to control Mail under **System Settings → Privacy & Security → Automation**. Bloodle removes its temporary EPUB copy after the handoff. If Mail fails, Bloodle won't retry via SMTP. Check Outbox and Sent before resending.

### SMTP (Linux default, optional on macOS)

Use `./bloodle send README.md --via smtp` to select SMTP explicitly. This requires curl 8.3+ with SMTP support and a provider that accepts password-based SMTP over TLS. On macOS Bloodle uses `/usr/bin/curl`. Choose `smtp` during setup, or configure delivery entirely through the environment:

```sh
export BLOODLE_KINDLE='your-device@kindle.com'
export BLOODLE_FROM='you@gmail.com'
export BLOODLE_SMTP_URL='smtps://smtp.gmail.com:465'
```

Use `smtps://host:465` for implicit TLS or `smtp://host:587` for required STARTTLS. Set `BLOODLE_SMTP_USER` if your login differs from `BLOODLE_FROM`.

On macOS, interactive setup can store your app password in Keychain. If you use the environment variables above instead, run this once and enter the app password at the prompt. Keep `-w` last so the password stays out of command history. Repeat if the server or login changes.

```sh
security add-generic-password -U -s "bloodle:$BLOODLE_SMTP_URL" -a "${BLOODLE_SMTP_USER:-$BLOODLE_FROM}" -w
```

On Linux, supply `BLOODLE_SMTP_PASSWORD` through your password manager. This environment variable also overrides Keychain on macOS. Don't put your password in a shell profile.

### After sending

An existing `.epub` is attached unchanged, so `--title` only applies to new conversions. Success means Apple Mail or your SMTP server accepted the message. Check your inbox for Amazon verification or rejection messages, then sync your Kindle.
