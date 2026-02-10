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

**Phase 0: Foundation** (Week 1-2)

We're in the initial development phase, setting up the project structure and basic Matrix integration.

- ✅ Project structure initialized
- ✅ Tauri + Svelte client framework
- ✅ Matrix SDK integration
- ✅ Basic authentication flow
- ✅ Adaptive layouts (Desktop/Mobile)
- ✅ Screen size detection system
- 🚧 UI components and routing
- 📋 File sharing features (upcoming)
- 📋 Voice/video calls (upcoming)

## 🏗️ Architecture

### Technology Stack

**Client (Desktop)**
- **Tauri v2** - Native desktop runtime with Rust backend
- **Svelte 4** - Efficient reactive UI framework
- **TypeScript** - Type-safe development
- **Tailwind CSS** - Utility-first styling
- **matrix-rust-sdk** - Matrix protocol implementation
- **Adaptive Components** - Desktop/Mobile responsive architecture

**Server (Future)**
- **Conduit** - Lightweight Matrix homeserver in Rust
- **Custom extensions** - Hotline-specific features

**Bridges (Future)**
- Classic protocol support for Hotline, Carracho, Wired, KDX

### Project Structure

```
hotline-connect-2.0/
├── client/                 # Tauri + React desktop app
│   ├── src-tauri/         # Rust backend
│   └── src/               # React frontend
├── server/                # Custom Matrix homeserver (future)
├── bridges/               # Protocol bridges (future)
├── shared/                # Shared Rust libraries
└── docs/                  # Documentation
```

## 🛠️ Development Setup

### Prerequisites

- **Rust** 1.70+ ([Install](https://rustup.rs/))
- **Node.js** 20+ ([Install](https://nodejs.org/))
- **System dependencies** (Linux):
  ```bash
  sudo apt update
  sudo apt install -y \
    libwebkit2gtk-4.1-dev \
    build-essential \
    curl \
    wget \
    file \
    libssl-dev \
    libayatana-appindicator3-dev \
    librsvg2-dev
  ```

### Getting Started

1. **Clone the repository**
   ```bash
   git clone https://github.com/DaCodeChick/Hotline.git
   cd Hotline
   ```

2. **Install dependencies**
   ```bash
   cd client
   npm install
   ```

3. **Run in development mode**
   ```bash
   npm run tauri dev
   ```

### Building for Production

```bash
cd client
npm run tauri build
```

The compiled application will be in `client/src-tauri/target/release/`.

## 🗺️ Roadmap

### Phase 0: Foundation (Week 1-2) ✅
- Project setup and structure
- Basic Matrix connection
- Authentication UI

### Phase 1: Core MVP (Week 3-5)
- Room list and chat view
- Send/receive messages
- User lists and profiles
- Create/join rooms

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
- [Tauri](https://tauri.app) for the amazing desktop framework
- The original Hotline Connect community
- All contributors and supporters

## 📞 Contact

- **GitHub Issues**: For bug reports and feature requests
- **Project Repository**: https://github.com/DaCodeChick/Hotline

---

Built with ❤️ for privacy-conscious users everywhere
