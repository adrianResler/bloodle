# Third-party notices

Bloodle uses the [Blood 0.0.26](https://github.com/anomalyco/blood/tree/v0.0.26) standard library, `md`, `image`, `zip`, and the Blood UI packages and their dependencies recorded in [package.lock](package.lock). Blood is copyright © 2026 Anomaly and licensed under MIT.

When distributing a Bloodle binary, include Bloodle's [LICENSE](LICENSE), this file and the [licenses/blood](licenses/blood) directory. It contains the pinned toolchain's original [MIT license](licenses/blood/LICENSE), [Unicode license](licenses/blood/UNICODE-LICENSE.txt) and [third-party notices](licenses/blood/THIRD-PARTY-NOTICES.md). The upstream notices cover the full toolchain, including components Bloodle doesn't use.

Bloodle links to the system's [libxml2](https://gitlab.gnome.org/GNOME/libxml2) and runs [curl](https://curl.se/docs/copyright.html) as a separate program. This repository doesn't bundle either. If you package those tools or libraries, include the notices for the versions you distribute.

Cover typography uses system fonts through Core Text and Core Graphics on macOS or dynamically linked [Pango](https://pango.gnome.org/), [GLib](https://docs.gtk.org/glib/) and [Cairo](https://www.cairographics.org/) on Linux. Bloodle doesn't bundle these libraries or font files.
