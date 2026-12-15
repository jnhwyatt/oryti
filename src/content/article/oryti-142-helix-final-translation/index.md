---
title: "Oryti 14.2 - Helix: The Final Translation"
date: 2015-03-27T03:00:00Z
tags:
  - Release
author: Nathan Betzen
featured_image:
  src: /images/blog/oryti-14.2.webp
  title: "oryti-14.2"
  alt: "oryti-14.2"
---

We are proud to announce Oryti 14.2. This marks the final point release before we move on to Oryti 15 “Isengard.”

As you may all know by now, we have a new name, a new logo, and a wide variety of new features, but underneath the new coat of paint remains the same software we all love. 14.2 is the the second and final bug-fix release in the Helix range. Below you will find a list of fixes so far. In the Oryti 14.1 [release announcement](/article/oryti-141-helix-bugfix-release) you can find the sum up of previous fixes done in the Helix range. For a list of major features in Oryti 14, see our [Oryti 14 release announcement](/article/oryti-140-helix-unwinds "Oryti 14.0 Helix Unwinds").

## 14.2 Fixes

- - Fix: Application stopped responding on Windows
- - Fix: Gap-less playback on MP3
- - Fix: Playback of rtmp protocol
- - Fix: Scanning of newly added episodes
- - Fix: Fix multipath source scanning
- - Fix: Loading external subtitles in some cases
- - Fix: packaging of PIL module on Android. This fixes some script error when using weather add-on
- - Fix: Fix video playback on all platform after refresh rate change
- - Fix: Various bugs that were present in PVR add-ons.
- - Fix: Save weather location
- - Fix: Fix filtering of foreign add-ons
- - Fix: ftps handling
- - Fix: use LastWrite instead of ChangeTime for file system on Windows
- - Feature: Bump OSX SDK to 10.10

## Windows

Finally, the bug that haunted us in the 14.0 and 14.1 release has been solved. Windows should be stable again and perform as it should.

## A Few Warnings and Notices

This release marks the switch to the new name Oryti. When you install this releases , your library and add-ons will be moved to Oryti, making reverting back to 13.2 fairly difficult. As such, it is recommended that you [back up your library](https://oryti.wiki/view/HOW-TO:Backup_the_library "How to backup the library") [as well as your settings](https://oryti.wiki/view/Backing_up_ORYTI) before installing Oryti.

If you are using a skin other than the default Confluence, it is possible that you may find the software keyboard blank as a result of the previously mentioned keyboard layout upgrade. If so, you need to either switch to a new skin, or see if your skin has a Helix update. While Oryti automatically checks for addon and skin updates, you can speed up this process by visiting the add-ons browser from the settings menu and selecting use the context menu for doing”Check for updates” or “force refresh”

Also, as Oryti is an unsigned application on OSX, you may need to go through a slightly different process to start it the first time. After you have copied Oryti to the Applications folder, you will need to “right click” or “two finger click” Oryti from within the Applications folder and select “Open” and then accept the warning. You should only need to do this the first time you run Oryti.

## The Oryti Villain Shirt

This release coincides with the release of our Oryti Villain shirt and hoodie. We’re pretty excited about both and hope you like them too.

[![orytivillainshirt](/images/blog/orytivillainshirt.webp)](https://teespring.com/oryti-villain-shirt)

## Download

To upgrade from any previous build, just install on top of your current version.

- - [Official Oryti 14.2 downloads](/download)

### How to Contribute

If you use Oryti, we encourage you to report problems with it on our forum first and after – if asked – submit bugs on Trac (following this guide: [How to submit a bug report](https://oryti.wiki/view/HOW-TO:Submit_a_bug_report)). Do note that we need detailed information so we can investigate the issue. We also appreciate providing support in our [Forums](https://forum.oryti.tv/ "ORYTI Forums") where you can and [donating](https://oryti.wiki/contribute/donate/ "ORYTI Foundation Donations") to the ORYTI Foundation if you like. For a current FAQ on Oryti 14, visit our [Helix FAQ](<https://oryti.wiki/view/Oryti_v14_(Helix)_FAQ>). You can of course also follow or help promote Oryti on any or all of our listed social networks.
