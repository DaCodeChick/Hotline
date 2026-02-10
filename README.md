# Hotline Connect 2.0

> Privacy-first decentralized communication for the modern era

Hotline Connect 2.0 is the successor to Hotline Connect 1.x, rebuilt from the ground up using the [Matrix](https://matrix.org) open standard for decentralized communication. It combines the nostalgic spirit of classic communication platforms (Hotline, Carracho, Wired, KDX) with modern features like voice/video chat, screen sharing, and collaborative whiteboards.

## 🎯 Project Vision

In an age where platforms are increasingly invasive of user privacy, Hotline Connect 2.0 provides:

- **Decentralized architecture** - No single point of control
- **End-to-end encryption** - Your data stays yours
- **Federation support** - Connect servers across organizations and friend groups
- **Classic features** - Chatrooms, forums, instant messaging, file sharing
- **Modern capabilities** - Voice/video, screen sharing, collaborative tools
- **Open source** - Transparent and community-driven

## 🚀 Current Status

**Phase 1: Core MVP** (Current)

Native Qt 6/C++ client with core Matrix features implemented.

- ✅ Project structure initialized
- ✅ Qt 6 + libQuotient client (native, no WebView)
- ✅ Matrix SDK integration (libQuotient)
- ✅ Login with Matrix credentials
- ✅ Demo mode for exploration
- ✅ Room list and chat view
- ✅ Send/receive messages
- ✅ Member list and room management
- ✅ Create/join rooms
- 📋 File sharing features (upcoming)
- 📋 Voice/video calls (upcoming)

## 🏗️ Architecture

### Technology Stack

**Client (Desktop)**
- **Qt 6** - Native cross-platform UI framework
- **C++23** - Modern C++ with latest features
- **libQuotient** - Official Qt Matrix SDK
- **CMake** - Cross-platform build system

**Server (Future)**
- **Conduit** - Lightweight Matrix homeserver in Rust
- **Custom extensions** - Hotline-specific features

**Bridges (Future)**
- Classic protocol support for Hotline, Carracho, Wired, KDX

### Project Structure

```
hotline-connect-2.0/
├── client/                 # Qt 6 + C++ desktop app
│   ├── src/               # C++ source files
│   ├── include/           # Header files
│   ├── resources/         # Qt resources
│   └── CMakeLists.txt     # Build configuration
├── server/                # Custom Matrix homeserver (future)
├── bridges/               # Protocol bridges (future)
├── shared/                # Shared Rust libraries
└── docs/                  # Documentation
```

## 🛠️ Development Setup

### Prerequisites

- **Qt 6.9+** ([Install](https://www.qt.io/download-open-source))
- **CMake 3.24+** ([Install](https://cmake.org/download/))
- **C++23 compiler** (GCC 13+, Clang 17+, or MSVC 2022+)
- **System dependencies** (Linux):
  ```bash
  sudo pacman -S qt6-base qt6-multimedia libquotient cmake gcc
  # Or on Debian/Ubuntu:
  sudo apt install qt6-base-dev libqt6multimedia6 libquotient-dev cmake build-essential
  ```

### Getting Started

1. **Clone the repository**
   ```bash
   git clone https://github.com/DaCodeChick/Hotline.git
   cd Hotline
   ```

2. **Build the client**
   ```bash
   cd client
   mkdir build && cd build
   cmake ..
   make -j$(nproc)
   ```

3. **Run the application**
   ```bash
   ./bin/HotlineConnect
   ```

### Building for Production

```bash
cd client
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
sudo make install
```

The compiled application will be in `client/build/bin/HotlineConnect`.

## 🗺️ Roadmap

### Phase 0: Foundation (Week 1-2) ✅
- Project setup and structure
- Initial Tauri client (later replaced)
- Basic Matrix connection

### Phase 1: Core MVP (Week 3-5) ✅
- **Complete Qt 6/C++ rewrite** for native performance
- Room list and chat view
- Send/receive messages
- User lists and profiles
- Create/join rooms
- Demo mode for testing

### Phase 2: File Sharing (Week 6-7)
- File upload/download
- File browser (Hotline-style)
- Progress indicators
- File metadata

### Phase 3: Polish & Essential Features (Week 8-9)
- Direct messages
- Notifications
- Theming (dark/light mode)
- Settings panel
- **Target: v0.1 Alpha Release**

### Phase 4: Modern Features (Week 10-14)
- Voice/video calls
- Screen sharing
- Collaborative whiteboard
- Rich formatting

### Phase 5: Protocol Bridges (Week 15+)
- Hotline 1.x compatibility
- Carracho, Wired, KDX bridges

### Phase 6: Custom Server (Month 4+)
- Conduit customization
- Admin panel
- Federation management

## 🤝 Contributing

We welcome contributions! This project is in early development, so please reach out if you'd like to get involved.

### Development Process

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the Apache License 2.0 - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- [Matrix.org](https://matrix.org) for the open communication protocol
- [Qt Project](https://www.qt.io) for the amazing cross-platform framework
- [libQuotient](https://github.com/quotient-im/libQuotient) for the Qt Matrix SDK
- The original Hotline Connect community
- All contributors and supporters

## 📞 Contact

- **GitHub Issues**: For bug reports and feature requests
- **Project Repository**: https://github.com/DaCodeChick/Hotline

---

Built with ❤️ for privacy-conscious users everywhere
