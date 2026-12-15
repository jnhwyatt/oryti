---
title: "ORYTI 13 Gotham - on its way to Beta status"
date: 2014-01-17T03:00:00Z
tags:
  - Community
author: Martijn Kaijser
featured_image:
  src: /images/blog/oryti-gotham-teaser-purple.webp
  title: "oryti-gotham-teaser-purple"
  alt: "oryti-gotham-teaser-purple"
---

In the last [blog post](/article/oryti-13-gotham--november-and-december "“ORYTI 13 Gotham – November and December”") we already told you we are working hard towards a Beta release. There are still some things that need to be improved before we are confident on releasing a Beta. We will of course keep you posted when that time comes. Work continues by the developers to iron out the know remaining issues as much as possible. Thanks to the users who install our latest development builds, the remaining problems become known and we try to address these. Do note we may not be able to address all issues reported, as time and available developers are limited. We all try our best but we hope all of you will understand this and we need to accept that some issues will remain.  
 If you are a developer and you are confident enough to dive into our source code and fix it, we would appreciate it very much if you would create a so called pull-request on our github page for code review so it might be included.

## Call to Gotham alpha users

As it stands now it’s highly unlikely there will be another monthly release before Beta release as there isn’t a merge window any more like we had in the previous months. The monthly builds were done at the end of the month to mark the most stable Gotham version. However now we only do bug fixing, each build we create daily should become better and better. This also means you can download and install the most recent nightly build quite safely to have the most up to date version running. Because of this we would like to ask if possible to upgrade to the last available “nightly build” (the links can be found at the end). As I just mentioned these builds should be considered more stable than any previous monthly Gotham release. There should be no reason to keep using any older monthly build. This would also help to identify any remaining issues left and helps us make the upcoming Gotham release a great one. Here’s the quite technical [change log](https://github.com/oryti/oryti/compare/Gotham_alpha11...master "Alpha 12 Changelog") since last monthly release.

**Additional note:**  
 Especially for Android users there is a great benefit of installing the Gotham version over Frodo as it contains a vast amount of improvements which were to intrusive to be included in the Frodo 12.3 release. Also Gotham has an Android release for x86 hardware architecture which some manufacturers start using. Before downloading see if your device uses ARM or x86 hardware.

## Frodo users

As we have mentioned in the [Frodo 12.3](/article/oryti-123-frodo-fixes "ORYTI 12.3 – Frodo fixes!") release blog it was the last release in that line. This also means there will be no more bug fixing done for Frodo. We know there are some issues left for that release but we need to move onwards. So if you are experiencing problems we would like to ask if possible to try out a Gotham nightly build to see if the issue persists and we may be able to fix it.

## Add-ons

As already mentioned in previous blog posts like “_[Note to Add-on developers](https://oryti.wiki/oryti-13-gotham-note-to-add-on-developers/)_” and “[_Feature freeze_](https://oryti.wiki/gotham-13-0-feature-freeze/)” when installing a Gotham build you might face the fact that certain add-ons will report their selves no longer compatible. It takes some time for add-on developers to adjust and update their add-ons. Most of the add-ons found in the [ORYTI.org repository](https://oryti.wiki/view/Add-on_manager) have been updated. If you have acquired additional add-ons through a third-party repository or website please contact those websites, forums or developer(s) where you downloaded them from. As almost any add-ons (except a few) are created by third-party developers we are not responsible for their maintenance or if you experiences problems with them. So again it is best to try and contact the developer and help him track down why it fails so he can try fixing it. Only for add-ons that are located in our ORYTI.org repository you can browse the [add-on website](http://addons.oryti.org/) and see if there is already a quick link to the dedicated forum thread. If not you can find most of them here: [Add-ons Help and Support](https://forum.oryti.tv/forumdisplay.php?fid=27). Be sure to also read the additional [Forum rules](https://forum.oryti.tv/forumdisplay.php?fid=199) before posting.

**Empty repository:**  
 If the repository list is empty or you are suspect you don’t receive any add-on updates you can try fixing it with _Force refresh_. Bring up the _[context menu](https://oryti.wiki/view/Context_menu "Context menu")_ when the _repository is highlighted_ and select _Force refresh_. This will re-download the list from the server and hopefully the add-ons will show. This should work for the default ORYTI.org repositories or any 3rd party repository installed. Updating will take some time so be patient. If after some time you still have add-ons listed you may need to check you network connection.  
 Wiki link: [_Empty repository list_](https://oryti.wiki/view/Add-on_manager)

## List of Gotham blogs

For people who want to read up the developments and various improvements done since Frodo here’s a quick reference list in reverse order:

[ORYTI 13 Gotham – November and December](/article/oryti-13-gotham-its-way-beta-status "“ORYTI 13 Gotham – November and December”")  
[ORYTI 13 – Gotham: Note to Add-on developers](/oryti-13-gotham-note-to-add-on-developers/http%3A "ORYTI 13 – Gotham: Note to Add-on developers")  
[Making Subtitle Search Better](/article/making-subtitle-search-better "“Making Subtitle Search Better”")[ORYTI 13 Gotham – September and October](/article/oryti-13-gotham--september-and-october "“ORYTI 13 Gotham – September and October”")  
[Gotham 13.0 Feature freeze](/article/gotham-130-feature-freeze)  
[ORYTI DevCon 2013 LiveBlog](/article/oryti-devcon-2013-liveblog "“ORYTI DevCon 2013 LiveBlog”")  
[ORYTI 13 Gotham – August](/article/oryti-13-gotham-august-cycle "“ORYTI 13 – Gotham – August Cycle”")  
[ORYTI 13 Gotham – June and July](/article/oryti-13-gotham-june-and-july-cycles "“ORYTI 13 -Gotham – June and July Cycles”")  
[ORYTI 13 Gotham – April and May](/article/oryti-13-gotham-april-and-may-cycles " “ORYTI 13 – Gotham – April and May cycles”")  
[ORYTI 13 Gotham – March](/article/oryti-13-gotham-march-cycle "“ORYTI 13 – Gotham – March Cycle”")  
[ORYTI 13 Gotham – February](/article/oryti-13-gotham-february-cycle "“ORYTI 13 – Gotham – February Cycle”")

## Conclusion

Should want to download and install ORYTI, please visit our download page.

- [Official ORYTI downloads](https://oryti.wiki/download/)

### How to Contribute

If you use these builds, we encourage you to submit bugs in Trac (following this guide: [How to submit a bug report](https://oryti.wiki/view/HOW-TO:Submit_a_bug_report)), provide support in our [Forums](https://forum.oryti.tv/ "ORYTI Forums") where you can, or [donate](https://oryti.wiki/contribute/donate/ "ORYTI Foundation Donations") to the Foundation if you like. For a current FAQ on ORYTI 13, visit our [Gotham FAQ](<https://oryti.wiki/view/ORYTI_v13_(Gotham)_FAQ> "ORYTI 13 FAQ").
