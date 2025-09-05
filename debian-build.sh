#!/bin/bash
echo "Building bup .deb package..."
rm -f bup_*.deb

make clean
make

if [ ! -f bup ]; then
  echo "Build failed: bup binary not found"
  exit 1
fi

echo "Creating package..."
dpkg-deb --build . bup_1.0_amd64.deb

echo "Package created: bup_1.0_amd64.deb"
