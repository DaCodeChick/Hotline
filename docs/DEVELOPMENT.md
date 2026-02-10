# Development Guide

Quick reference for developing Hotline Connect 2.0.

## Prerequisites

Make sure you have installed:

- **Rust** 1.70+ - `curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh`
- **Node.js** 20+ - `nvm install 20` (or from nodejs.org)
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

## Quick Start

```bash
# Clone the repository
git clone https://github.com/DaCodeChick/Hotline.git
cd Hotline

# Install frontend dependencies
cd client
npm install

# Run in development mode
npm run tauri dev
```

## Common Commands

### Development

```bash
# Run app in development mode (hot reload)
cd client
npm run tauri dev

# Build for production
npm run tauri build

# Type check TypeScript
npm run build
```

### Rust

```bash
# Check Rust code
cargo check

# Run tests
cargo test

# Format code
cargo fmt

# Lint code
cargo clippy
```

### Frontend

```bash
# Start Vite dev server only (without Tauri)
cd client
npm run dev

# Build frontend only
npm run build

# Preview production build
npm run preview
```

## Project Structure

```
Hotline/
├── Cargo.toml              # Rust workspace configuration
├── LICENSE                 # Apache 2.0 license
├── README.md              # Project overview
├── .gitignore             # Git ignore rules
│
├── client/                # Desktop application
│   ├── src-tauri/        # Tauri Rust backend
│   │   ├── src/
│   │   │   ├── main.rs        # Entry point
│   │   │   ├── commands.rs    # Tauri commands (IPC)
│   │   │   ├── matrix.rs      # Matrix SDK integration
│   │   │   └── state.rs       # App state management
│   │   ├── Cargo.toml
│   │   ├── build.rs
│   │   └── tauri.conf.json
│   │
│   ├── src/              # React frontend
│   │   ├── App.tsx       # Main app component
│   │   ├── main.tsx      # React entry point
│   │   └── index.css     # Global styles (Tailwind)
│   │
│   ├── package.json
│   ├── tsconfig.json
│   ├── vite.config.ts
│   └── tailwind.config.js
│
├── docs/                 # Documentation
│   ├── ARCHITECTURE.md   # Architecture overview
│   └── CONTRIBUTING.md   # Contribution guidelines
│
├── server/              # (Future) Custom homeserver
├── bridges/             # (Future) Protocol bridges
└── shared/              # (Future) Shared Rust libraries
```

## Development Workflow

### 1. Frontend Development

When working on UI:

```bash
cd client
npm run tauri dev
```

Changes to React components will hot-reload automatically.

### 2. Backend Development

When working on Rust code:

```bash
cd client
npm run tauri dev
```

Tauri will rebuild on Rust file changes (takes a bit longer).

### 3. Both Frontend and Backend

You can work on both simultaneously - Vite handles frontend hot reload,
and Tauri rebuilds the backend when needed.

## Testing Matrix Integration

### Using matrix.org (Public Server)

1. Create a test account at https://app.element.io
2. In the app, use these credentials:
   - Homeserver: `https://matrix.org`
   - Username: `@yourusername:matrix.org`
   - Password: (your password)

### Using Local Conduit (Future)

Once we have the custom server:

```bash
# Run local homeserver
cd server
cargo run

# In client, connect to:
# Homeserver: http://localhost:6167
```

## Debugging

### Rust Logs

Set environment variable:
```bash
RUST_LOG=debug npm run tauri dev
```

Levels: `error`, `warn`, `info`, `debug`, `trace`

### React DevTools

Install browser extension:
- [Chrome](https://chrome.google.com/webstore/detail/react-developer-tools/fmkadmapgofadopljbjfkapdkoienihi)
- [Firefox](https://addons.mozilla.org/en-US/firefox/addon/react-devtools/)

### Tauri DevTools

Open dev console in running app: `Ctrl+Shift+I` (Linux/Windows) or `Cmd+Option+I` (macOS)

## Common Issues

### Build Fails: "command not found: tauri"

Install Tauri CLI:
```bash
npm install
```

### Build Fails: "webkit2gtk not found"

Install system dependencies (see Prerequisites above).

### Can't Connect to Matrix

- Check homeserver URL (must start with `https://`)
- Verify credentials
- Check firewall/network
- Look at console logs for errors

### Hot Reload Not Working

- Kill the dev server and restart
- Clear browser cache
- Check for TypeScript errors

## Making Changes

1. Create a feature branch:
   ```bash
   git checkout -b feature/your-feature
   ```

2. Make your changes

3. Test thoroughly:
   ```bash
   cargo test
   cargo clippy
   npm run build
   ```

4. Commit with conventional commits:
   ```bash
   git commit -m "feat: add room list view"
   ```

5. Push and create PR:
   ```bash
   git push origin feature/your-feature
   ```

## Phase 0 Goals (Current)

- [x] Project structure
- [x] Tauri + React setup
- [x] Matrix SDK integration
- [x] Basic authentication flow
- [ ] Run the app successfully
- [ ] Test Matrix login
- [ ] Basic UI components

## Next Steps

Once Phase 0 is complete, we'll move to Phase 1:
- Room list view
- Message view
- Send/receive messages
- User lists

## Resources

- [Tauri Docs](https://tauri.app)
- [Matrix Specification](https://spec.matrix.org)
- [Matrix Rust SDK](https://github.com/matrix-org/matrix-rust-sdk)
- [React Docs](https://react.dev)
- [Tailwind CSS](https://tailwindcss.com)

## Getting Help

- Check existing documentation
- Look at code comments
- Open an issue on GitHub
- Ask in project discussions
