import org.onyz.shell as OnyzOS

// Says when any desktop's layout changes, which KWin's QML has no way to
// hear from D-Bus by itself. On its own and loaded by file name, so without
// onyz-shell the snap layouts still work.
OnyzOS.ArrangedWindows {}
