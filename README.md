<h1 align="center">
  <img src="assets/bloodle-title.png" width="100%" alt="Bloodle">
</h1>

**Send articles and Markdown notes to your Kindle from the terminal.** Bloodle makes an EPUB 3 on your computer and sends it through Apple Mail or SMTP. You can also keep the EPUB and read it in any compatible app.

```sh
./bloodle send 'https://lucumr.pocoo.org/2026/12/27/endings-and-beginnings/'
./bloodle send notes.md
./bloodle send book.epub
```

Bloodle runs on macOS and Linux. It fetches articles directly from the source website. Markdown conversion works offline. You don't need a Bloodle account or a conversion service.

Every new EPUB gets a locally generated sunset cover with the book title and, when available, the article's author and publication. Use `--title` to change the title on the cover and in your library. Very long titles may end in an ellipsis on the cover only. Bloodle sends existing EPUBs unchanged.

[Build from source](#build-from-source) · [Set up Kindle delivery](#set-up-kindle-delivery) · [Convert without sending](#convert-without-sending) · [Contribute](CONTRIBUTING.md)

## Build from source

Bloodle is written in [Blood](https://blood-lang.org/) with C bridges for HTML parsing and system fonts. Install Git and the prerequisites for your platform:

- macOS 15+ on Apple Silicon: install Xcode Command Line Tools with `xcode-select --install`. In the terminal where you'll build or test, run `export CPATH="$(xcrun --show-sdk-path)/usr/include/libxml2"`.
- Linux (x86-64 or arm64): install Clang 16+, curl, the libxml2 and Pango/Cairo development headers, and fonts (`libxml2-dev libpango1.0-dev libcairo2-dev fonts-dejavu-core` on Debian and Ubuntu). Install fonts for the scripts you read. Check [Blood's system requirements](https://github.com/anomalyco/blood/tree/v0.0.26#get-started) for CPU and glibc versions.

Install the [Blood toolchain](https://blood-lang.org/) if you don't have it. The project pins version 0.0.26.

```sh
curl -fsSL https://blood-lang.org/install.sh | sh -s -- --version 0.0.26
export PATH="$HOME/.blood/bin:$PATH"
```

Build and try a local conversion. This creates `first.epub` from a short note without sending email.

```sh
git clone https://github.com/adrianResler/bloodle.git
cd bloodle
blood build -o bloodle
printf '# First book\n\nHello from **Bloodle**.\n' | ./bloodle convert - -o first.epub
```

Open `first.epub` in Apple Books or your preferred EPUB reader. Run `./bloodle --help` for the command reference.

### Try the macOS app

On Apple Silicon with macOS 15 or later, build the experimental [Blood UI](desktop/) app from the repository root with the same toolchain:

```sh
bash desktop/build.sh
open .blood/Bloodle.app
```

Paste an article URL, choose a Markdown file or use **Paste Markdown** to import clipboard text. Optionally change the title, then choose **Save EPUB** for a local copy or **Send to Kindle** to review delivery. Existing EPUBs can only be sent unchanged. Markdown conversion works offline.

**Set up Kindle** opens the same delivery settings as `bloodle init`. Enter your Kindle address and choose Apple Mail or SMTP. For SMTP, enter your server and sender, then use **Set app password in Keychain**. Saving settings sends nothing. Use **Send test book** to review a welcome book, or **Settings** to make changes later. On the review screen you can switch methods for one book. Only **Send now** submits email. Allow Bloodle to control Mail if macOS asks.

The app bundles the CLI and shares its configuration and Keychain entries. Finder-launched apps don’t normally inherit variables from your shell. This build is signed locally for development and isn’t notarized.

## Convert without sending

### Web articles

```sh
./bloodle convert 'https://lucumr.pocoo.org/2026/12/27/endings-and-beginnings/'
```

This saves `Endings and Beginnings.epub` in the current directory. `send` uses the same naming rules for the attachment. Bloodle prefers the article headline, removes matching site labels and keeps the author separate in the EPUB metadata. If there's no title, it uses the last part of the URL or the hostname, without query parameters.

Use `--title` to choose the book title and automatic filename, or `-o` to choose just the output path. Bloodle removes unsafe filename characters and limits the filename stem to 180 bytes without shortening the title inside the EPUB.

```sh
./bloodle convert 'https://lucumr.pocoo.org/2026/12/27/endings-and-beginnings/' --title 'Year in Review'
./bloodle convert 'https://lucumr.pocoo.org/2026/12/27/endings-and-beginnings/' -o article.epub
```

Use a public HTTP or HTTPS link to a UTF-8 HTML page. Bloodle looks for an article or main region, then falls back to the area around the headline or the page body. It keeps web links, adds second-level headings to the table of contents and includes a link to the original. Author and publication date come from page metadata when available.

Extraction is best effort. Bloodle doesn't run JavaScript, use browser logins or download images. Images become their alt text. Only share the resulting EPUB if the source URL, including any query parameters, is safe to share.

### Markdown notes

```sh
./bloodle convert CONTRIBUTING.md -o guide.epub
printf 'One **small** note.\n' | ./bloodle convert - -o note.epub --title 'Weekend reading'
```

Use `-` for standard input or output. Supply UTF-8 Markdown. Bloodle uses a leading `# Heading` as the book title or falls back to `Untitled`. `--title` overrides it. Choose a new output path: Bloodle refuses to overwrite an existing file.

This first version makes a single English-language chapter. It supports lists, tables, code blocks and web links. Use absolute links: other files are not bundled. Raw HTML appears as text. Notes containing images are rejected until embedding is supported.

## Set up Kindle delivery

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
./bloodle send CONTRIBUTING.md --via mail
printf 'Read **later**.\n' | ./bloodle send - --title 'Reminder'
./bloodle send article.epub
```

Each command sends one message without a compose preview. On first use, allow your terminal to control Mail under **System Settings → Privacy & Security → Automation**. Bloodle removes its temporary EPUB copy after the handoff. If Mail fails, Bloodle won't retry via SMTP. Check Outbox and Sent before resending.

### SMTP (Linux default, optional on macOS)

Use `./bloodle send CONTRIBUTING.md --via smtp` to select SMTP explicitly. This requires curl 8.3+ with SMTP support and a provider that accepts password-based SMTP over TLS. On macOS Bloodle uses `/usr/bin/curl`. Choose `smtp` during setup, or configure delivery entirely through the environment:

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

### If a book doesn't arrive

An existing `.epub` is attached unchanged, so `--title` only applies to new conversions. Success means Apple Mail or your SMTP server accepted the message. Check your inbox for Amazon verification or rejection messages, then sync your Kindle.

If nothing arrives, confirm that the actual sender matches the address you approved in Amazon, especially if you use multiple Mail accounts. Run `./bloodle init` to check the destination and sender. Press Enter at the test prompt to avoid sending another copy.

## Privacy and sharing

`send` shares the EPUB with your email provider and Amazon. An article EPUB includes the final URL after redirects, including its query string. Avoid links with private access tokens. Only send material you have permission to use.

## Contributing and security

Found an article that converts poorly? [Open an issue](https://github.com/adrianResler/bloodle/issues/new) with a public example and what went wrong. See [Contributing](CONTRIBUTING.md) for local checks and [Security](SECURITY.md) for private reports.

## License

Bloodle is available under the [MIT License](LICENSE). See [third-party notices](THIRD-PARTY-NOTICES.md) for dependencies. The license covers the software, not the articles or books you convert.

Bloodle is an independent project. Amazon does not sponsor or endorse it. Kindle is a trademark of Amazon.com, Inc. or its affiliates.
