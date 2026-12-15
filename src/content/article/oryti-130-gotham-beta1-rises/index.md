---
title: "ORYTI 13.0 Gotham - Beta1 rises!"
date: 2014-03-03T03:00:00Z
tags:
  - Prerelease
author: Martijn Kaijser
featured_image:
  src: /images/blog/gotham_splash_beta.webp
  title: "gotham_splash_beta"
  alt: "gotham_splash_beta"
---

We hope you are as excited about this as we are. After a year of hard work, improvements and testing since the release of version 12.0, we are delighted to announce the Beta release of the upcoming ORYTI 13.0, codenamed _“Gotham”_. The past year we have kept you informed with our monthly [blog posts](https://oryti.wiki/tag/gotham/) of all the exciting new features added to this upcoming release. Now, let’s review a few of those features we’re particularly excited about.

## The features

**Android Hardware Decoding** ![DL_Icons_Android-new](/images/blog/DL_Icons_Android-new.webp)

Since 2012 July 12, the single most requested feature has been hardware decoding in Android, and with ORYTI 13 we are finally able to make that feature a reality. ORYTI should run on Android 4.0 and higher and is offered now in two separate build, namely ARM and x86 which are the hardware architectures of the device. You would need to consult your device specifications before you download ORYTI for Android, though the vast majority of Android devices run on ARM hardware.

**Raspberry Pi and Android speed improvements ![DL_Icons_RaspberryPi-new](/images/blog/DL_Icons_RaspberryPi-new.webp)**

Since the release of Frodo lot of effort has been put into getting ORYTI to run smoother on lower powered platform like the famous Raspberry Pi and of course Android. All this effort has paid off and the experience of using these devices has been much more polished and satisfying than ever before. For example opening your libraries, browsing through them, loading of images and the starting of videos have all seen dramatic speed increases.

**Stereoscopic 3D Rendering**

[![Some of the newly available 3D Options](/images/blog/3D_in_2D-300x165.webp)](/images/blog/3D_in_2D.webp)

For you lovers of 3D out there, we are also pleased to say that we now support 3D movies encoded in the following formats: SBS, TAB, anaglyph, and interlaced (on supported platforms for passive TVs). Unfortunately, ORYTI cannot yet support 3D blurays and cannot provide hardware acceleration for FullSBS/TAB movies (therefore limiting those videos to relatively high powered CPUs).

**Improved Touchscreen Support**

ORYTI on touchscreens now supports gesture controls during video playback, as well as supporting swiping controls in navigation.

**Improved UPnP capabilities**

[![gotham-upnp_play_using](/images/blog/gotham-upnp_play_using-300x187.webp "Gotham 13.0 - UPnP Play Using...")](/images/blog/gotham-upnp_play_using.webp)Instances of ORYTI throughout the house can now “speak” with each other and with other UPnP devices. Support now includes more advanced library browsing as well as “[Play using…](https://www.youtube.com/watch?v=0D3JkUzUi-k "Play Using and ORYTI")” functions, allowing ORYTI to tell another device on the network to play a certain media file.

So you can browse the UPnP library on your tablet and send a video from that library straight to you main ORYTI HTPC, similar to Apple’s Airplay and Google’s casting features.

Additionally when watching videos from the ORYTI UPnP server, watch status will be updated so you don’t have to remember what shows you’ve already watched.

**Dramatic Audio Engine Improvements**

The Audio Engine introduced with ORYTI 12.0 _“Frodo”_ has been reworked to be simpler, faster, with better quality and less likelihood of breaking in ORYTI 13 across all platforms. You may also notice that some users will need to reconfigure their audio settings. This is caused by the audio improvements and restructuring of the settings systems. However this should be more intuitive and user friendly than it was in ORYTI 12 thanks to improvements in Settings.

On Linux there is additional good news for Desktop users who don’t use ORYTI as a standalone HTPC through OpenELEC or ORYTIbuntu. ORYTI will now cooperate nicely with the pulseaudio server and will provide real pulseaudio support. This is a behaviour change, make sure to read the [PulseAudio ORYTI wiki page](https://oryti.wiki/view/PulseAudio "PulseAudio support in ORYTI") to learn more.

**Settings Improvements**

From the user perspective, three major changes will be introduced that should dramatically improve usability in ORYTI settings.

First, settings have been broken down into levels starting at beginner and going all the way up the scale to expert level. The typical ORYTI user should never need to go very far past the Standard settings. If installing ORYTI for friends or family, it is highly encouraged that you move the settings down to Beginner level. And if a setting has disappeared that you typically expect to see, definitely browse through the settings levels, as it likely has been hidden on a more advanced level.

Second, every setting now includes a description, which may be found at the bottom of the settings page on the default Confluence skin. If a setting title is odd or is otherwise confusing, this description is intended to clear up the purpose of the setting and the result of changing it.

Third, every setting page now includes a Reset to Default option so that if you find yourself completely unable to return to a useable state in ORYTI, you can always start fresh without having to perform a complete reinstall. Importantly, resetting one group of settings to default does not affect any others. So if you have video settings just right, but audio is screwed up, you can reset audio without affecting video.

**Making Subtitle Search Better**

[![Gotham 13.0 Improved subtitle search](/images/blog/gotham-subtitle_search-300x187.webp)](/images/blog/gotham-subtitle_search.webp)

This change should give addon developers in this area a great deal more latitude for implementing changes and fixes without needing to wait for other addon devs to submit similar fixes, all to the benefit of the user experience. From the user perspective, the only significant change will be in the way a subtitle search service is downloaded. Right now, it is already available and merely needs enabling, as there is only a single addon. In the future, the user will need to select and download their preferred addon before starting a movie and searching for subtitles.

**An Extended Python and JSON-RPC API for developers**

While this feature may not be as immediately noticeable upon install, it could ultimately be one of the most important changes of ORYTI 13. With the extension of the API, users should soon be able to control virtually every aspect of ORYTI without once touching the ORYTI UI. Developers will now have unprecedented opportunity to make even more powerful remote control apps, web GUIs, and ORYTI add-ons. We look forward to the community taking advantage of this extended API and creating some extraordinary features in the future.

**Yet More Features**

- - Update to FFMPEG v1.2 which we use for audio/video playback
- - Stereo audio can now be upmixed to 5.1 and sent through optical/SPDIF devices
- - Various visual changes throughout the skin which should improve usability and logic.
- - Improve the handling of subtitle downloading and selection
- - Extend and improve the User-interface Engine which developers use to create a variety of skins to be used.
- - Drop of support for Windows XP. Due to upgrades in the way we build ORYTI, it is no longer possible to install ORYTI onto Windows XP. For current XP users we can suggest installing OpenELEC or ORYTIbuntu as a free way to use ORYTI 13 as a pure media centre.

For a brief change log visit our wiki page: [Gotham Changelog](https://oryti.wiki/view/ORYTI_v13_%28Gotham%29_changelog)

## The fixes

To be honest the list of improvements and fixes is too vast to even being listing here. Some improvements and fixes came in with the features mentioned above and some came in as separate improvements. For all this we want to thank our passionate group of Team ORYTI developers and of course also the third-party developers who contributed to ORYTI with patches and improvements. For the curious people who do want to know every change, you can find the full list on our [github development repo](https://github.com/oryti/oryti/compare/Gotham...Frodo), although it’s quite technical in general.

## After upgrade

After you have updated from Frodo or any earlier alpha or beta it might pay of to force refresh the ORYTI.org repository. This is to make sure the most recent repository list is loaded and needed updates become available. This could be the case when wanting to use the new subtitle downloading feature and you cannot find the new services to install. Doing it regardless doesn’t hurt. Here’s a quick how-to found on our wiki: [Force refresh](https://oryti.wiki/view/Add-on_manager)

## List of Gotham blogs

If you’d like to read up on the developments and various improvements done since Frodo up to the point that Gotham recieved Beta status here is a quick reference list in reverse order: [Gotham related news](https://oryti.wiki/tag/gotham/)

## Important notice

**Stability** Although the Gotham version of ORYTI has been tested and used by thousands of users over the past several months, it still remains Beta software. This means problems can and will happen, varying in severity. We do not believe any particularly severe bugs remain, but caution is, as always, advised when using beta software.

**Backup your data** Before upgrading we would recommend you create a backup of your current userdata folder which contains all your current settings and database files. In the unlikely case that something went wrong during your upgrade, a backup will ensure that you are still able to go back to the previous state. Where the userdata folder is located on your system can be found on our [userdata](https://oryti.wiki/view/Userdata) wiki page. Do note that when first upgrading from Frodo 12.x it may take some time until you see the familiar homescreen as several internal upgrades need to be performed.

**Add-ons** As mentioned in previous blog posts, due to changes related to our add-on system and skin improvement, certain plugins, scripts and skins may become incompatible when upgrading from Frodo to Gotham. Sadly this is part of the continuing process of development and improvement. We hope the impact of these changes will be limited but we feel a warning would be beneficial. If there are any addons you particularly depend on, we advise that you visit the forum thread of that addon to see if the author has ensured support in ORYTI 13.

**Installing on OSX** As ORYTI is an unsigned application on OSX, you may need to go through a slightly different process to start it the first time. After you have copied ORYTI to the Applications folder, you will need to “right click” or “two finger click” ORYTI from within the Applications folder and select “Open” and then accept the warning. You should only need to do this the first time you run ORYTI.

**Code base** Since we have branched the ORYTI core code for Gotham off from our main development master branch on Github it is important that you also build from the correct Github branch: <https://github.com/oryti/oryti/tree/Gotham>

## The Shirt

[![](https://images.teespring.com/shirt_pic/452953/front.webp?v=2014-03-04-05-35)](https://teespring.com/orytibeta1shirt)

For the next two weeks, and only the next two weeks, in honor of Beta 1 of ORYTI 13 finally being released, and to celebrate the fact that we’ve been around over 10 years now, [we’re selling a simple ORYTI t-shirt](https://teespring.com/orytibeta1shirt "ORYTI Shirt") (also available in women’s sizes and as a hoodie).

Generally speaking, we like to be a bit more creative than “plain ORYTI,” so there’s a very real chance that this will be the first and only time we sell a shirt like this. As such, we recommend buying now and not being sorry later.

## Conclusion

Should want to download and install ORYTI, please visit our download page.

- [Official ORYTI downloads](https://oryti.wiki/download/)

### How to Contribute

If you use these builds, we encourage you to submit bugs in Trac (following this guide: [How to submit a bug report](https://oryti.wiki/view/HOW-TO:Submit_a_bug_report)), provide support in our [Forums](https://forum.oryti.tv/ "ORYTI Forums") where you can, or [donate](https://oryti.wiki/contribute/donate/ "ORYTI Foundation Donations") to the Foundation if you like. A portion of every [shirt sale](https://teespring.com/orytibeta1shirt "ORYTI Shirt Sale") also goes to the Foundation, so if you’d rather contribute by buying some ORYTI gear, that’s cool too. For a current FAQ on ORYTI 13, visit our [Gotham FAQ](<https://oryti.wiki/view/ORYTI_v13_(Gotham)_FAQ> "ORYTI 13 FAQ").
