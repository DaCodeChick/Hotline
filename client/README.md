# Hotline Connect 2.0 - Qt 6/C++ Client

A native, high-performance Matrix chat client built with Qt 6 and C++.

## Overview

This is the new **native Qt 6 client** for Hotline Connect, replacing the previous Tauri/Svelte web-based implementation. This client provides a true native experience with better performance, lower resource usage, and no Wayland compatibility issues.

## Features

**Implemented:**
- ✅ Matrix protocol support via libQuotient
- ✅ Login dialog with homeserver, username, password
- ✅ Demo mode with pre-populated mock rooms
- ✅ Room list sidebar with create/join buttons
- ✅ Chat view with full message timeline rendering
- ✅ Member list sidebar showing room participants
- ✅ Create/join room dialogs
- ✅ Main window with three-panel layout
- ✅ Settings persistence (window geometry, last login)
- ✅ Auto-sync with Matrix homeserver
- ✅ Native Qt Widgets UI (fast, responsive)

**To Be Implemented:**
- ⏳ File uploads/downloads
- ⏳ Rich message formatting (Markdown, HTML)
- ⏳ User profiles and avatars
- ⏳ Read receipts and typing indicators
- ⏳ Voice/video calls
- ⏳ Protocol bridges (Hotline 1.x, Carracho)

## Requirements

### System Dependencies
- **Qt 6.10+** (Core, Gui, Widgets, Network, Multimedia)
- **libQuotient 0.9+** (Matrix SDK for Qt)
- **CMake 3.24+**
- **C++23 compiler** (GCC 15+, Clang 18+)

### Arch Linux
```bash
sudo pacman -S qt6-base libquotient cmake gcc
```

### Ubuntu/Debian
```bash
sudo apt install qt6-base-dev libquotient-dev cmake g++
```

## Building

```bash
cd client
mkdir build && cd build
cmake ..
make -j$(nproc)
```

The executable will be at: `build/bin/HotlineConnect`

## Running

```bash
./build/bin/HotlineConnect
```

Or install system-wide:
```bash
sudo make install
```

## Project Structure

```
client/
├── CMakeLists.txt          # Build configuration
├── src/
│   ├── main.cpp            # Entry point
│   ├── core/               # Core application logic
│   │   ├── application.cpp
│   │   ├── settings.cpp
│   │   ├── matrix_client.cpp
│   │   └── demo_data.cpp
│   ├── models/             # Data models (placeholder)
│   ├── views/              # UI components
│   │   ├── main_window.cpp
│   │   ├── login_dialog.cpp
│   │   ├── room_list_widget.cpp
│   │   └── chat_view_widget.cpp
│   └── controllers/        # Business logic (placeholder)
├── include/                # Header files
└── resources/              # Icons, stylesheets, etc.
```

## Architecture

**libQuotient Integration:**
- Uses `Quotient::Connection` for Matrix homeserver connection
- `Quotient::Room` objects represent Matrix rooms
- Automatic sync with signal/slot connections
- Qt's event loop handles all async operations

**Qt Widgets UI:**
- `QMainWindow` - Main application window
- `QSplitter` - Resizable sidebar/content split
- `QListWidget` - Room list
- `QTextEdit` - Message display
- `QLineEdit` - Message input

**Design Pattern:**
- Application singleton manages global state
- MatrixClient wraps libQuotient Connection
- Settings uses QSettings for persistence
- Views emit signals, controllers handle logic

## Why Qt Instead of Tauri?

The original Tauri/Svelte client had several issues:
1. **Wayland crashes** - WebKit2GTK incompatibility on KDE Plasma/Wayland
2. **"Webby" feel** - Felt like a web app, not a native app
3. **Resource usage** - Embedded browser engine overhead
4. **Startup time** - Slower cold start

The Qt client solves all of these:
- ✅ **Native widgets** - True native look and feel
- ✅ **Wayland support** - Qt handles Wayland/X11 seamlessly
- ✅ **Performance** - Faster, lower memory usage
- ✅ **Instant startup** - No browser engine to initialize

## Development

### Adding New Features
1. Create header in `include/`
2. Implement in `src/`
3. Add to `CMakeLists.txt` SOURCES/HEADERS
4. Rebuild with `make`

### Debugging
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
gdb ./bin/HotlineConnect
```

### Code Style
- **C++23** modern features
- **Qt naming** - camelCase for methods, m_prefix for members
- **RAII** - Smart pointers, automatic cleanup
- **Signals/Slots** - Qt's event system for communication

## Roadmap

### Phase 2 (Next)
- Full message timeline with proper event rendering
- User list sidebar with avatars
- Create/join room dialogs with form validation
- Room settings dialog

### Phase 3
- File uploads/downloads with progress
- Image/video thumbnails in chat
- Rich text formatting support
- Search functionality

### Phase 4
- Voice/video calls via WebRTC
- Screen sharing
- E2E encryption verification UI

### Phase 5
- Protocol bridges (Hotline 1.x, Carracho, IRC)
- Custom themes/styling
- Plugin system

## License

See main project LICENSE file.

## Credits

- **Matrix Protocol**: matrix.org
- **libQuotient**: github.com/quotient-im/libQuotient
- **Qt Framework**: qt.io

## Contributing

This is part of the Hotline Connect 2.0 project. See main README for contributing guidelines.
