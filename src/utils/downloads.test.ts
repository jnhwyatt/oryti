import { describe, expect, it } from "vitest";
import {
  buildReceiptDownloadUrl,
  getDownloadType,
  getDownloadHref,
  getPlatformDisplayName,
  getReceiptDownloadName,
  isAllowedReceiptDownloadUrl,
} from "./downloads";

describe("download routing", () => {
  it.each([
    "https://mirrors.oryti.tv/releases/windows/win64/oryti.exe?https=1",
    "https://mirrors.oryti.tv/releases/osx/arm64/oryti.dmg?https=1",
    "https://mirrors.oryti.tv/releases/android/arm64-v8a/oryti.apk?https=1",
    "https://mirrors.oryti.tv/releases/darwin/tvos/oryti.deb?https=1",
    "https://mirrors.oryti.tv/releases/webos/oryti.ipk?https=1",
  ])("treats direct binary URLs as receipt binaries: %s", url => {
    expect(getDownloadType({ url })).toBe("receipt_binary");
  });

  it("keeps mirror folders as directory links", () => {
    expect(
      getDownloadType({
        url: "https://mirrors.oryti.tv/nightlies/windows/win64/master/",
      }),
    ).toBe("mirror_directory");
  });

  it("keeps stores and install guides external", () => {
    expect(
      getDownloadType({
        url: "https://play.google.com/store/apps/details?id=org.oryti.oryti",
      }),
    ).toBe("external");
    expect(
      getDownloadType({
        url: "https://oryti.wiki/view/HOW-TO:Install_Oryti_for_Linux?https=1",
      }),
    ).toBe("external");
  });

  it("uses explicit download type before extension fallback", () => {
    expect(
      getDownloadType({
        download_type: "external",
        url: "https://example.com/oryti.exe",
      }),
    ).toBe("external");
  });

  it("only honors explicit receipt routing for URLs accepted by the receipt page", () => {
    expect(
      getDownloadType({
        download_type: "receipt_binary",
        url: "https://mirrors.oryti.tv/releases/windows/win64/oryti.exe?https=1",
      }),
    ).toBe("receipt_binary");
    expect(
      getDownloadType({
        download_type: "receipt_binary",
        url: "https://example.com/oryti.exe",
      }),
    ).toBe("external");
    expect(
      getDownloadHref({
        platform: "Windows",
        name: "Invalid receipt binary",
        download_type: "receipt_binary",
        url: "https://example.com/oryti.exe",
      }),
    ).toBe("https://example.com/oryti.exe");
  });

  it("keeps non-mirror binary URLs external by default", () => {
    expect(getDownloadType({ url: "https://example.com/oryti.exe" })).toBe(
      "external",
    );
  });

  it("builds an encoded receipt URL for the selected binary", () => {
    expect(
      buildReceiptDownloadUrl({
        platform: "Windows",
        url: "https://mirrors.oryti.tv/releases/windows/win64/oryti.exe?https=1",
      }),
    ).toBe(
      "/download/thanks/windows?url=https%3A%2F%2Fmirrors.oryti.tv%2Freleases%2Fwindows%2Fwin64%2Foryti.exe%3Fhttps%3D1",
    );
  });

  it("routes receipt binaries to the receipt page and keeps other links direct", () => {
    expect(
      getDownloadHref({
        platform: "macOS",
        name: "Apple Silicon (ARM64)",
        url: "https://mirrors.oryti.tv/releases/osx/arm64/oryti.dmg?https=1",
      }),
    ).toContain("/download/thanks/macos?");
    expect(
      getDownloadHref({
        platform: "macOS",
        name: "Apple Silicon (ARM64)",
        url: "https://mirrors.oryti.tv/releases/osx/arm64/oryti.dmg?https=1",
      }),
    ).not.toContain("name=");
    expect(
      getDownloadHref({
        platform: "Windows",
        name: "Windows Store",
        download_type: "external",
        url: "https://apps.microsoft.com/detail/9nblggh4t892",
      }),
    ).toBe("https://apps.microsoft.com/detail/9nblggh4t892");
  });

  it.each([
    ["ios", "iOS"],
    ["macos", "macOS"],
    ["raspberry-pi", "Raspberry Pi"],
    ["tvos", "tvOS"],
    ["webos", "webOS"],
    ["windows", "Windows"],
  ])("uses the canonical platform display name for %s", (slug, name) => {
    expect(getPlatformDisplayName(slug)).toBe(name);
  });

  it.each([
    "https://mirrors.oryti.tv/releases/windows/win64/oryti.exe?https=1",
    "https://mirrors.oryti.tv/releases/osx/arm64/oryti.dmg",
    "https://mirrors.oryti.tv/releases/android/arm64-v8a/oryti.apk?https=1",
    "https://mirrors.oryti.tv/releases/darwin/tvos/oryti.deb",
    "https://mirrors.oryti.tv/releases/webos/oryti.ipk?https=1",
  ])("allows official Oryti binary receipt URLs: %s", url => {
    expect(isAllowedReceiptDownloadUrl(url)).toBe(true);
  });

  it.each([
    "",
    "javascript:alert(1)",
    "data:text/html,download",
    "https://mirrors.oryti.tv:8080/releases/windows/win64/oryti.exe",
    "http://mirrors.oryti.tv/releases/windows/win64/oryti.exe",
    "https://example.com/oryti.exe",
    "https://mirrors.oryti.tv/nightlies/windows/win64/master/",
    "https://mirrors.oryti.tv/releases/windows/win64/oryti.zip",
  ])("blocks non-official or non-binary receipt URLs: %s", url => {
    expect(isAllowedReceiptDownloadUrl(url)).toBe(false);
  });

  it("derives the receipt display name from the allowed URL", () => {
    expect(
      getReceiptDownloadName(
        "https://mirrors.oryti.tv/releases/windows/win64/oryti-21.3-Omega-x64.exe?https=1",
      ),
    ).toBe("oryti-21.3-Omega-x64.exe");
  });

  it("falls back to a generic receipt display name for invalid URLs", () => {
    expect(getReceiptDownloadName("https://example.com/MALWARE.exe")).toBe(
      "Oryti download",
    );
  });
});
