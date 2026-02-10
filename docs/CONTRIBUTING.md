# Contributing to Hotline Connect 2.0

Thank you for your interest in contributing to Hotline Connect 2.0! We welcome contributions from everyone.

## Table of Contents

- [Code of Conduct](#code-of-conduct)
- [Getting Started](#getting-started)
- [Development Workflow](#development-workflow)
- [Coding Standards](#coding-standards)
- [Commit Messages](#commit-messages)
- [Pull Request Process](#pull-request-process)
- [Project Structure](#project-structure)

## Code of Conduct

### Our Standards

- Be respectful and inclusive
- Accept constructive criticism gracefully
- Focus on what's best for the community
- Show empathy towards others

## Getting Started

### Prerequisites

See [README.md](../README.md) for system requirements and setup instructions.

### Setting Up Your Development Environment

1. Fork the repository on GitHub
2. Clone your fork:
   ```bash
   git clone https://github.com/YOUR_USERNAME/Hotline.git
   cd Hotline
   ```

3. Add upstream remote:
   ```bash
   git remote add upstream https://github.com/DaCodeChick/Hotline.git
   ```

4. Install dependencies:
   ```bash
   cd client
   npm install
   ```

5. Run the development server:
   ```bash
   npm run tauri dev
   ```

## Development Workflow

### Before Starting Work

1. Check existing issues and PRs to avoid duplicate work
2. For major changes, open an issue first to discuss
3. Update your fork:
   ```bash
   git checkout main
   git pull upstream main
   ```

### Creating a Feature Branch

```bash
git checkout -b feature/your-feature-name
# or
git checkout -b fix/bug-description
```

### Making Changes

1. Write your code
2. Test your changes thoroughly
3. Ensure code follows project standards
4. Update documentation as needed

### Testing

```bash
# Run Rust tests
cargo test

# Run TypeScript type checking
cd client
npm run build

# Manual testing
npm run tauri dev
```

## Coding Standards

### Rust

- Follow [Rust API Guidelines](https://rust-lang.github.io/api-guidelines/)
- Use `cargo fmt` for formatting
- Run `cargo clippy` for linting
- Add documentation comments for public APIs
- Handle errors properly (no unwrap in production code)

Example:
```rust
/// Logs in to Matrix with the provided credentials.
///
/// # Arguments
///
/// * `client` - The Matrix client instance
/// * `username` - The user's Matrix ID
/// * `password` - The user's password
///
/// # Errors
///
/// Returns an error if login fails.
pub async fn login(
    client: &Client,
    username: &str,
    password: &str,
) -> Result<()> {
    // Implementation
}
```

### TypeScript/React

- Use TypeScript for all new code
- Follow functional component patterns
- Use hooks for state management
- PropTypes are not needed (TypeScript handles this)
- Follow React best practices

Example:
```typescript
interface MessageProps {
  content: string;
  sender: string;
  timestamp: number;
}

export function Message({ content, sender, timestamp }: MessageProps) {
  return (
    <div className="message">
      <span className="sender">{sender}</span>
      <p>{content}</p>
      <time>{new Date(timestamp).toLocaleString()}</time>
    </div>
  );
}
```

### CSS/Styling

- Use Tailwind CSS utility classes
- Follow mobile-first responsive design
- Use semantic color names (not hardcoded hex values)
- Keep custom CSS minimal

## Commit Messages

We follow the [Conventional Commits](https://www.conventionalcommits.org/) specification.

### Format

```
<type>(<scope>): <subject>

<body>

<footer>
```

### Types

- `feat`: New feature
- `fix`: Bug fix
- `docs`: Documentation changes
- `style`: Code style changes (formatting, etc.)
- `refactor`: Code refactoring
- `test`: Adding or updating tests
- `chore`: Maintenance tasks

### Examples

```
feat(auth): add Matrix login functionality

Implements Matrix authentication using matrix-rust-sdk.
Includes login form UI and Tauri command integration.

Closes #42
```

```
fix(chat): prevent duplicate messages in room view

Messages were appearing twice due to sync race condition.
Added deduplication logic based on event_id.
```

## Pull Request Process

### Before Submitting

1. Ensure all tests pass
2. Update documentation
3. Rebase on latest main:
   ```bash
   git fetch upstream
   git rebase upstream/main
   ```

### Submitting

1. Push your branch to your fork:
   ```bash
   git push origin feature/your-feature-name
   ```

2. Open a Pull Request on GitHub

3. Fill out the PR template:
   - Describe your changes
   - Link related issues
   - Note any breaking changes
   - Add screenshots for UI changes

### PR Review Process

- Maintainers will review your PR
- Address feedback by pushing new commits
- Once approved, your PR will be merged
- Delete your feature branch after merging

## Project Structure

```
hotline-connect-2.0/
├── client/
│   ├── src-tauri/        # Rust backend
│   │   ├── src/
│   │   │   ├── main.rs   # App entry point
│   │   │   ├── commands.rs  # Tauri commands
│   │   │   ├── matrix.rs    # Matrix SDK integration
│   │   │   └── state.rs     # App state
│   │   ├── Cargo.toml
│   │   └── tauri.conf.json
│   │
│   └── src/              # React frontend
│       ├── components/   # UI components
│       ├── features/     # Feature modules
│       ├── hooks/        # Custom React hooks
│       └── App.tsx       # Main app component
│
├── docs/                 # Documentation
├── server/              # Future: Custom homeserver
└── bridges/             # Future: Protocol bridges
```

## Areas for Contribution

### Current Priorities (Phase 0-1)

- [ ] UI component library
- [ ] Room list view
- [ ] Message view with infinite scroll
- [ ] File upload/download UI
- [ ] Settings panel
- [ ] Dark/light theme implementation

### Future Work

- [ ] Voice/video calling
- [ ] Screen sharing
- [ ] Collaborative whiteboard
- [ ] Protocol bridges
- [ ] Custom homeserver
- [ ] Mobile support

## Getting Help

- Open an issue for bugs or feature requests
- Check existing documentation
- Ask questions in issues or discussions

## License

By contributing, you agree that your contributions will be licensed under the Apache License 2.0.

---

Thank you for contributing to Hotline Connect 2.0!
