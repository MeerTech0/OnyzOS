#!/bin/sh
# Runs the trim bar's and crop frame's tests off screen. Needs qmltestrunner
# and onyz-ui; further arguments go to qmltestrunner, such as -import <dir>.
set -e
here=$(cd "$(dirname "$0")" && pwd)
module=$(mktemp -d)/OnyzOS/Videos
mkdir -p "$module"
cp "$here"/../../qml/TrimBar.qml "$here"/../../qml/CropFrame.qml "$here"/../../qml/VideosStyle.qml "$module/"
printf 'module OnyzOS.Videos\nsingleton VideosStyle 1.0 VideosStyle.qml\nTrimBar 1.0 TrimBar.qml\nCropFrame 1.0 CropFrame.qml\n' > "$module/qmldir"
export QT_QPA_PLATFORM=offscreen QT_QUICK_BACKEND=software
exec "${QMLTESTRUNNER:-qmltestrunner}" -import "${module%/OnyzOS/Videos}" -input "$here" "$@"
