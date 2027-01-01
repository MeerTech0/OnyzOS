#pragma once

class QQmlEngine;

// Starting and stopping the widgets inside an engine, shared by
// onyz-edgewidgets on its own and onyz-session's edgewidgets part.
namespace EdgeCore
{
// Takes org.onyz.EdgeWidgets and shows the stacks; false if another
// copy holds the name or the QML fails to load.
__attribute__((visibility("default"))) bool start(QQmlEngine *engine);
__attribute__((visibility("default"))) void stop();
__attribute__((visibility("default"))) bool running();
}
