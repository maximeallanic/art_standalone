# This fork (branch `atl-m3e`)

art_standalone is the Android Runtime and libcore packaged to run on a Linux host. This branch adds what the ATL fork (`android_translation_layer`) needs:

* **Native bridge**: load the bridge with the bionic linker, an app ISA option for a runtime started directly, the `liblog` R API, `android.os.Build` left to the framework, `RegisterNatives` calling translated natives through the bridge. This lets ART run an app whose native code is for another CPU. The translator (Berberis) is not published here.
* `libandroidfw` C API: `ResTable_config_setBcp47Locale` (apps get their own locale resources).
* `dex2oat`: a local variable without a type descriptor no longer crashes the ELF writer.

## Status

* Beta. Written and tested on one machine (HP Dragonfly Chromebook "Redrix", Debian, GNOME) by Maxime Allanic with an AI assistant (Claude, Anthropic); every change was reviewed and tested by the author. Not tested on other hardware or distributions.
* The branch `atl-m3e` is upstream `master` (merged at 381138f5, 2026-12-06) plus our commits. `master` of this repository mirrors upstream untouched. Upstream is https://gitlab.com/android_translation_layer/art_standalone : bugs in code that is not listed above belong there.
* Where upstream implemented the same thing (android.preference framework, AlertDialog.setView, the j.l.Object invoke-interface fix, wolfssljni sessions) the upstream version wins; where ours adds to it, ours is kept on top.
* Licence: unchanged from upstream (see LICENSE files in the tree).

## How this branch is kept

`atl-m3e` is rebuilt by merging upstream `master` into our work; history of our commits is preserved (author: the noreply address of the GitHub account).
