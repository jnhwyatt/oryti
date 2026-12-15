---
title: "ORYTI 12.2 - Even More Frodo!"
date: 2013-05-02T04:00:00Z
tags:
  - Release
author: Nathan Betzen
featured_image:
  src: /images/blog/zappy-frodo-background-680.webp
  title: "zappy-frodo-background-680"
  alt: "zappy-frodo-background-680"
---

About a month and a half after the release of ORYTI 12.1, we are happy to announce ORYTI 12.2 with substantial fixes for 12.1 and 12.0 across all platforms. Fixes include:

- Fixed infinite loop on addon dependencies, resolves crashing problem that arrose immediately post 12.1 launch
- Numerous UPnP fixes
- Memory leak fixed when ORYTI is minimized
- Various Raspberry Pi playback fixes and software codec support
- Fixed OSX audio mixing
- Fixed some audio-related crashes in Linux builds
- AirPlay fixes
- Bluray folder resume-bookmarks now work
- Ability to scan for new content on file folders has been reimplemented
- Language updates from Transifex

Fixes from 12.1 included:

- ORYTI now supports using OSX’s default output device for audio as well as hardware decoding with Intel GPUs in OSX
- ORYTI no longer hogs audio for Linux and on resume audio will continue to work in Linux
- Full iPhone 5 resolution is now enabled
- Volume buttons on Android devices now control Android volume, rather than ORYTI volume
- Volume buttons on OSX devices once again control OSX volume, rather than ORYTI volume
- Player optimization on the Raspberry Pi, including more efficient playback, better subtitle support, and many crash fixes
- iOS 6 support on the AppleTV 2.
- ORYTI does not crash when listed on the AppleTV top shelf
- Added support for additional Xbox 360 controller types
- Broader and more intelligent support for CEC devices
- Fixed problems with several addons due to broken binary read/write in our python interface
- Language fixes, including 7 new languages: Albanian, Burmese, Malay, Persian (Iran), Tamil (India), Uzbek, Vietnamese
- AirPlay fixes, including making discovery of ORYTI more reliable on OSX
- Numerous crashing and stability fixes across all platforms

For all users interested in maximum stability, we highly recommend that you update from 12.1 to 12.2. This is the ORYTI you were looking for.

### Updating

To update to ORYTI 12.2, please visit our [download page](https://oryti.wiki/download/ "ORYTI Download Page"), which includes downloads for Windows, OSX, and Android, and instructions for Linux, iOS, the Apple TV, and the Raspberry Pi. ORYTIbuntu users can see [these instructions](https://oryti.wiki/view/ORYTIbuntu "ORYTIbuntu Upgrade") for upgrading to 12.2 using **ppa:team-oryti/ppa**.

If you have any problems read the [Frodo FAQ](https://oryti.wiki/view/ORYTI_v12_%28Frodo%29_FAQ), the [Raspberry Pi FAQ](https://oryti.wiki/view/Raspberry_Pi_FAQ "Raspberry Pi FAQ"), or the [Android FAQ](https://oryti.wiki/view/Android_FAQ "Android FAQ"), depending on your version.

### How To Help

If you would like to help with ORYTI, we encourage you to submit bugs in Trac, provide support in our [Forums](https://forum.oryti.tv/ "ORYTI Forums") where you can, or [donate](https://oryti.wiki/contribute/donate/ "ORYTI Foundation Donations") to the Foundation if you like.

For those of you who are tracking and submitting bugs: You may notice that Github has an “Issues” section. The Team would very much appreciate it if you did not submit bug reports through that section, but rather continued to use the forums and Trac. At the moment, the Team is using Issues as a concise means of grouping and identifying particular bugs that they gather from the forum and Trac sources. Thanks for your help!
