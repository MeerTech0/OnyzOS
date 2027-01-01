import QtQuick
import org.onyz.shell as OnyzOS

// The shape behind an app's icon, or the whole pill when that app is the
// only button in it.
Rectangle {
    property bool alone: false
    readonly property int reach: Style.spaced && alone ? OnyzOS.TaskbarStyle.pillGap : 0
    readonly property int sides: (Style.vertical ? Style.insetAcross : Style.insetAlong) - reach
    readonly property int ends: (Style.vertical ? Style.insetAlong : Style.insetAcross) - reach

    anchors.fill: parent
    anchors.leftMargin: sides
    anchors.rightMargin: sides
    anchors.topMargin: ends
    anchors.bottomMargin: ends
    radius: reach > 0 ? OnyzOS.TaskbarStyle.pillRadius : Math.min(Style.highlightRadius, width / 2)
}
