# YouTube Wii U (development scaffold)

Aroma/WUHB-oriented native Wii U homebrew project. This is an **early build scaffold**, not a working YouTube client yet.

## Current status
- WUT Makefile project structure
- GitHub Actions workflow for cloud builds
- Initial RPX/WUHB build target
- Minimal process loop for validating the toolchain

## Important limitations
This scaffold does not yet implement the final GamePad/TV interface, YouTube search, account login, or video playback. YouTube's current web/API delivery and codec requirements need separate investigation; do not assume that a successful WUHB build means streaming works.

## Build
The GitHub Actions workflow uses the official `devkitpro/devkitppc` container and runs `make`.
The expected artifact is `YouTubeWiiU.wuhb`.

## Install on Wii U
After a successful build, copy the WUHB to:
`SD:/wiiu/apps/YouTubeWiiU/YouTubeWiiU.wuhb`

Aroma's Homebrew on Menu plugin is needed to show WUHB apps directly on the Wii U Menu.
