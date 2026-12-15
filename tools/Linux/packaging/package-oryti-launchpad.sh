#!/bin/bash

releaseversion=${VERSION:-"AUTO"}
epoch=${EPOCH:-"2"}
gitrev=${GITREV:-"$(git log -1 --pretty=format:"%h")"}
tag=${TAG:-${gitrev}}
tagrev=${tagrev:-"0"}
dists=${DISTS:-"lunar kinetic jammy focal"}
gpgkey=${GPG_KEY:-"jenkins (jenkins build bot) <jenkins@oryti.tv>"}
ppa=${PPA:-"nightly"}
debianrepo="${DEBIAN:-"https://github.com/oryti/oryti-packaging"}"

if [ "$releaseversion" = "AUTO" ]; then
  majorversion="$(awk '/VERSION_MAJOR/ {print $2}' version.txt)"
  minorversion="$(awk '/VERSION_MINOR/ {print $2}' version.txt)"
  releaseversion="${majorversion}.${minorversion}"
fi

version="${releaseversion}+git$(date '+%Y%m%d.%H%M')-${tag}"
debversion="${epoch}:${version}"
origtarball="oryti_${version}.orig.tar.gz"

declare -A PPAS=(
    ["nightly"]='ppa:team-oryti/oryti-nightly'
    ["unstable"]='ppa:team-oryti/unstable'
    ["stable"]='ppa:team-oryti/ppa'
    ["wsnipex-nightly"]='ppa:wsnipex/oryti-git'
    ["wsnipex-stable"]='ppa:wsnipex/oryti-stable'
)

# clean up before creating the source tarball
git clean -xfd

# set build info
date '+%Y%m%d' > BUILDDATE
echo $gitrev > VERSION

# download packaging files
wget -O - ${debianrepo}/archive/master.tar.gz | tar xzv --strip-components=1 --exclude=".git*" -f -
[ -d debian ] || { echo "ERROR: directory debian does not exist"; exit 3; }

# add tarballs for internal ffmpeg, libdvd
make -C tools/depends/target/ffmpeg download || { echo "Error downloading ffmpeg"; exit 2; }
make -C tools/depends/target/libdvdnav download || { echo "Error downloading libdvdnav"; exit 2; }
make -C tools/depends/target/libdvdread download || { echo "Error downloading libdvdread"; exit 2; }
make -C tools/depends/target/libdvdcss download || { echo "Error downloading libdvdcss"; exit 2; }
make -C tools/depends/target/dav1d download || { echo "Error downloading dav1d"; exit 2; }

# create orig tarball if needed
if grep -q quilt debian/source/format; then
  echo "origtarball: ${origtarball}"
  git archive -o ../${origtarball} ${gitrev}
fi


# build source packages
for dist in ${dists//,/ }; do
  echo "### Building for ${dist} ###"
  sed \
      -e "s/#PACKAGEVERSION#/${debversion}/" \
      -e "s/#TAGREV#/${tagrev}/" \
      -e "s/#DIST#/${dist}/g" \
    debian/changelog.in > debian/changelog

  echo "Changelog:"
  cat debian/changelog
  echo

  debuild -d -S -k"${gpgkey}"
  echo "### DONE ###"
done

# upload to PPA
echo "### Uploading to PPA ${PPAS[${ppa}]} ###"
dput ${PPAS[${ppa}]} ../oryti_${version}*.changes
if [ $? -eq 0 ]; then
  echo "### Successfully pushed ${version} to launchpad ###"
else
  echo "### ERROR could not upload package ###"
fi

