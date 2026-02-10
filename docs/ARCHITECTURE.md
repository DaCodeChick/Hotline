# Hotline Connect 2.0 Architecture

## Overview

Hotline Connect 2.0 is built on a layered architecture that separates concerns between the client, server, and protocol layers. This document describes the high-level architecture and key design decisions.

## Architecture Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                    CLIENT LAYER (Desktop)                    │
├─────────────────────────────────────────────────────────────┤
│  Tauri Application (Rust Backend + React Frontend)          │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐      │
│  │   Chat UI    │  │  Voice/Video │  │  Whiteboard  │      │
│  │   (React)    │  │   (WebRTC)   │  │  (Canvas)    │      │
│  └──────────────┘  └──────────────┘  └──────────────┘      │
│  ┌────────────────────────────────────────────────────┐     │
│  │        Matrix Rust SDK (via Tauri Bridge)         │     │
│  └────────────────────────────────────────────────────┘     │
└─────────────────────────────────────────────────────────────┘
                           │ HTTPS/WSS
                           ▼
┌─────────────────────────────────────────────────────────────┐
│                    SERVER LAYER (Future)                     │
├─────────────────────────────────────────────────────────────┤
│  Hotline Connect Homeserver (Conduit-based, Rust)           │
│  ┌────────────────┐  ┌────────────────┐                     │
│  │ Matrix C-S API │  │ Matrix S-S API │                     │
│  │   (Rooms/DMs)  │  │  (Federation)  │                     │
│  └────────────────┘  └────────────────┘                     │
│  ┌────────────────────────────────────┐                     │
│  │   RocksDB Embedded Database        │                     │
│  └────────────────────────────────────┘                     │
└─────────────────────────────────────────────────────────────┘
         │                    │                    │
         ▼                    ▼                    ▼
┌──────────────┐    ┌──────────────┐    ┌──────────────┐
│ Federation   │◄──►│  Protocol    │    │ File Transfer│
│ Manager      │    │  Bridges     │    │  Service     │
│ (Discovery)  │    │ (AppService) │    │  (Custom)    │
└──────────────┘    └──────────────┘    └──────────────┘
                           │
                           ▼
                  ┌─────────────────┐
                  │ Classic Servers │
                  │ Hotline/Carracho│
                  │ Wired/KDX       │
                  └─────────────────┘
```

## Core Components

### Client Layer

#### Tauri Application
- **Purpose**: Native desktop application wrapper
- **Technology**: Rust + WebKit
- **Responsibilities**:
  - Native OS integration
  - Secure IPC between frontend and backend
  - File system access
  - System notifications

#### React Frontend
- **Purpose**: User interface
- **Technology**: React 18, TypeScript, Tailwind CSS
- **Responsibilities**:
  - UI rendering and interaction
  - State management
  - Routing and navigation
  - Real-time updates

#### Matrix Rust SDK
- **Purpose**: Matrix protocol implementation
- **Technology**: Rust (matrix-sdk crate)
- **Responsibilities**:
  - Authentication and session management
  - Room sync and state
  - End-to-end encryption
  - Message send/receive
  - VoIP signaling

### Server Layer (Future)

#### Hotline Connect Homeserver
- **Purpose**: Matrix-compatible server with custom features
- **Based on**: Conduit
- **Responsibilities**:
  - Matrix Client-Server API
  - Matrix Server-Server API (federation)
  - Room state management
  - User authentication
  - Media storage

#### Custom Extensions
- Hotline-specific room types
- Enhanced file server metadata
- Forum-style threading
- Server announcements system

### Bridge Layer (Future)

#### Protocol Bridges
- **Purpose**: Connect to classic servers
- **Technology**: Matrix Application Services
- **Supported Protocols**:
  - Hotline 1.x
  - Carracho
  - Wired
  - KDX

## Data Flow

### Authentication Flow

```
User Input (UI) 
    → Tauri Command (IPC)
        → Matrix SDK (Rust)
            → HTTP Request to Homeserver
                → Store Session
                    → Update UI State
```

### Message Flow

```
Send Message:
User Input → Tauri Command → Matrix SDK → Homeserver → Federation → Other Servers

Receive Message:
Other Server → Federation → Homeserver → Sync → Matrix SDK → Event → UI Update
```

### File Transfer Flow

```
Upload:
File Selection → Read File (Tauri) → Upload via Matrix → Media Repository → Share URL

Download:
File URL → Download via Matrix → Save File (Tauri) → Open/Preview
```

## Security Architecture

### End-to-End Encryption

- **Protocol**: Matrix Olm/Megolm
- **Key Management**: Device-based keys, cross-signing
- **Verification**: QR codes, emoji verification
- **Backup**: Encrypted key backup to homeserver

### Data Storage

- **Client**: Local encrypted storage (matrix-sdk-store)
- **Server**: RocksDB with optional encryption at rest
- **Media**: Encrypted media repository

### Network Security

- **Transport**: TLS 1.3 for all connections
- **Certificate Validation**: Strict certificate pinning for known servers
- **API Security**: Token-based authentication

## State Management

### Client State

```typescript
AppState {
  auth: {
    isLoggedIn: boolean
    userId: string
    homeserver: string
  }
  rooms: {
    list: Room[]
    current: RoomId | null
    unread: Map<RoomId, number>
  }
  messages: {
    cache: Map<RoomId, Message[]>
    syncing: boolean
  }
  files: {
    uploads: Map<string, Progress>
    downloads: Map<string, Progress>
  }
  ui: {
    theme: 'light' | 'dark'
    sidebarOpen: boolean
  }
}
```

### Server State (Future)

- Room DAG (Directed Acyclic Graph)
- User sessions
- Federation state
- Media storage

## Database Schema (Future)

### Users Table
```sql
CREATE TABLE users (
    user_id TEXT PRIMARY KEY,
    password_hash TEXT,
    display_name TEXT,
    avatar_url TEXT,
    created_at INTEGER
)
```

### Rooms Table
```sql
CREATE TABLE rooms (
    room_id TEXT PRIMARY KEY,
    room_type TEXT,
    name TEXT,
    topic TEXT,
    created_at INTEGER
)
```

### Events Table
```sql
CREATE TABLE events (
    event_id TEXT PRIMARY KEY,
    room_id TEXT,
    sender TEXT,
    event_type TEXT,
    content TEXT,
    timestamp INTEGER
)
```

## Performance Considerations

### Client Optimization

- **Lazy Loading**: Load room data on-demand
- **Virtualization**: Render only visible messages
- **Caching**: Aggressive caching with invalidation
- **Debouncing**: Throttle expensive operations

### Server Optimization (Future)

- **RocksDB**: Fast embedded database
- **Async I/O**: Non-blocking operations with Tokio
- **Connection Pooling**: Reuse HTTP connections
- **Compression**: Gzip/Brotli for large payloads

## Scalability

### Horizontal Scaling (Future)

- Multiple homeserver instances behind load balancer
- Shared database (PostgreSQL cluster)
- Distributed media storage
- Redis for session management

### Federation Scaling

- Per-room federation (not all-to-all)
- Lazy federation (only sync when needed)
- Federation backoff for unreachable servers

## Testing Strategy

### Unit Tests
- Pure functions in Rust and TypeScript
- Matrix SDK command wrappers
- UI component logic

### Integration Tests
- Tauri command flows
- Matrix sync operations
- File upload/download

### End-to-End Tests
- Full user flows (login, chat, files)
- Cross-platform compatibility
- Performance benchmarks

## Deployment Architecture

### Client Distribution

- **Linux**: AppImage, .deb, Flatpak
- **Windows**: .msi installer (future)
- **macOS**: .app bundle, .dmg (future)

### Server Deployment (Future)

- **Docker**: Single container deployment
- **Docker Compose**: With PostgreSQL, Redis
- **Kubernetes**: For large deployments
- **Systemd**: Native Linux service

## Monitoring and Observability (Future)

### Logging

- **Client**: File-based logs with rotation
- **Server**: Structured logging (tracing crate)
- **Levels**: ERROR, WARN, INFO, DEBUG, TRACE

### Metrics

- **Client**: Crash reports, performance metrics
- **Server**: Request rates, latency, error rates
- **Federation**: Server connectivity, sync lag

### Tracing

- Distributed tracing for federation debugging
- OpenTelemetry integration

## Future Considerations

### Mobile Support
- Tauri Mobile for iOS/Android
- Shared codebase with desktop
- Platform-specific optimizations

### Web Version
- WebAssembly compilation
- Progressive Web App (PWA)
- Feature parity with desktop

### Plugin System
- Lua or WASM-based plugins
- Sandboxed execution
- Plugin marketplace

## References

- [Matrix Specification](https://spec.matrix.org)
- [Tauri Documentation](https://tauri.app)
- [Conduit Server](https://conduit.rs)
- [Matrix Rust SDK](https://github.com/matrix-org/matrix-rust-sdk)
