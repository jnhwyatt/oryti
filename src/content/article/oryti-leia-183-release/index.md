---
title: 'Oryti "Leia" 18.3 Release'
date: 2019-06-27T02:44:00Z
tags:
  - Release
author: Cris Silva (h.udo)
featured_image:
  src: /images/blog/oryti_18_3_leia.webp
  title: "Oryti 18.3 Leia Splashscreen"
  alt: "Oryti 18.3 Leia Splashscreen"
---

Two months have passed since our last bugfix release and already we have a new one ready for consumption. Fancy a few more features? There aren't any, with one teeny-tiny exception. Apparently DTS-HD audio only tracks are a thing and Oryti can now play them like any other music format. That's it. No more features. Seriously.

However, since Oryti 18.3 is a bugfix release, we have a boatload of erm... fixes. In fact, too many to mention. Below is a non-exhaustive list of (mostly) usability fixes.

#### Estuary

- Fixed favourites widget not scrolling properly on 16:10 displays
- Fixed API button was not reachable with a mouse on Settings window
- Fixed Skin Settings window scrollbar focus
- Fixed order of TV Show title and Episode title in Video Info dialog
- Added Search button to the side menu in the Video and Music windows
- Fixed Wall and Infowall views scroll to bottom on certain aspect-ratios
- Fixed broken side menu navigation in the Addon Browser window

#### PVR

- Fixed a Group Manager crash when adding a new group
- Fixed EPG UI corruption and/or EPG data not showing with newly added channels
- Fixed PVR guide window channel data being overwritten

#### Music

- Added support for DTS-HD audio tracks
- Fixed wrong album or artist thumb art being picked from scraper results

The remaining fixes are under the hood and range from addressing nasty memory leaks to DVD playback from HTTPS sources, with a couple of crash and burn events in between. **A special thanks to all the users that found a bug, took the time to report it and, in some cases, provided a fix.**

The full v18.3 changelog can be found in our [GitHub milestone](https://github.com/oryti/oryti/compare/18.2-Leia...18.3-Leia). If you want to read back on what was actually changed in v18 itself, you can find the corresponding articles in the blog posts - [Oryti 18](https://oryti.tv/article/oryti-180), [Oryti 18.1](https://oryti.tv/article/oryti-v181-leia-rc1) and [Oryti 18.2](https://oryti.tv/article/oryti-leia-182-release).

As usual, Oryti 18.3 availability on Google Play and Microsoft Store may take a few more days. Stay tuned.
