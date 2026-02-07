# Contributing to Jikan C++

Thank you for your interest in contributing to Jikan C++! This document provides guidelines and instructions for contributing.

## Table of Contents
- [Code of Conduct](#code-of-conduct)
- [Getting Started](#getting-started)
- [Development Setup](#development-setup)
- [Making Changes](#making-changes)
- [Coding Standards](#coding-standards)
- [Testing](#testing)
- [Submitting Changes](#submitting-changes)

## Code of Conduct

- Be respectful and inclusive
- Welcome newcomers and help them get started
- Focus on constructive feedback
- Assume good intentions

## Getting Started

1. **Fork** the repository on GitHub
2. **Clone** your fork locally:
   ```bash
   git clone https://github.com/YOUR_USERNAME/jikan-cpp.git
   cd jikan-cpp
   ```
3. **Add upstream** remote:
   ```bash
   git remote add upstream https://github.com/mhmmdyusran/jikan-cpp.git
   ```

## Development Setup

### Prerequisites
- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2019+)
- libcurl development headers
- Make

### Build
```bash
make static      # Build static library
make tests       # Build and run tests
make examples    # Build examples
```

### Project Structure
```
jikan-cpp/
├── include/jikan/      # Public headers
│   ├── endpoints/      # Endpoint classes
│   └── types/          # Data models
├── src/                # Implementation files
├── tests/              # Unit tests
├── examples/           # Example programs
└── third_party/        # Third-party dependencies
```

## Making Changes

### Branch Naming
- `feature/description` - New features
- `fix/description` - Bug fixes
- `docs/description` - Documentation updates
- `refactor/description` - Code refactoring

### Workflow
1. Create a new branch from `main`:
   ```bash
   git checkout main
   git pull upstream main
   git checkout -b feature/your-feature
   ```
2. Make your changes
3. Run tests:
   ```bash
   make clean && make tests
   ```
4. Commit your changes (see commit guidelines below)
5. Push to your fork:
   ```bash
   git push origin feature/your-feature
   ```
6. Open a Pull Request

## Coding Standards

### Style Guidelines
- **Indentation**: 4 spaces (no tabs)
- **Naming**:
  - Classes/Structs: `PascalCase`
  - Functions/Methods: `camelCase`
  - Variables: `snake_case`
  - Constants: `UPPER_SNAKE_CASE`
  - Private members: `trailing_underscore_`
- **Braces**: Same line for functions and control structures
- **Line length**: Max 100 characters

### Example
```cpp
class MyEndpoint {
public:
    void fetchData(int id);
    
private:
    std::shared_ptr<HttpClient> http_;
    int max_retries_ = 3;
};

void MyEndpoint::fetchData(int id) {
    if (id <= 0) {
        throw InvalidParameterException("ID must be positive");
    }
    // ...
}
```

### Headers
- Use `#pragma once` or include guards
- Include what you use (IWYU)
- Order: system headers, then project headers

### Documentation
- Document all public APIs with Doxygen-style comments
- Include `@brief`, `@param`, `@return`, `@throws` as appropriate

## Testing

### Running Tests
```bash
make tests            # Full tests (requires libcurl)
make test-standalone  # Standalone tests (no network)
```

### Writing Tests
- Place tests in `tests/` directory
- Use provided test macros (`TEST`, `ASSERT_EQ`, `ASSERT_TRUE`)
- Test both success and failure cases
- Include edge cases and boundary conditions

### Test Example
```cpp
TEST(my_feature_basic) {
    MyClass obj;
    ASSERT_TRUE(obj.isValid());
    ASSERT_EQ(obj.getValue(), 42);
    return true;
}
```

## Submitting Changes

### Commit Messages
Follow [Conventional Commits](https://www.conventionalcommits.org/):

```
type(scope): description

[optional body]
[optional footer]
```

Types:
- `feat`: New feature
- `fix`: Bug fix
- `docs`: Documentation
- `style`: Code style (formatting, no logic change)
- `refactor`: Code refactoring
- `test`: Adding tests
- `chore`: Maintenance tasks

Examples:
```
feat(anime): add getFullById method for complete anime data
fix(parser): handle null values in API response
docs(readme): add installation instructions for Windows
```

### Pull Request Guidelines
1. **Title**: Clear, concise description of changes
2. **Description**: 
   - What does this PR do?
   - Why is this change needed?
   - How was it tested?
3. **Size**: Keep PRs focused and reasonably sized
4. **Tests**: Include tests for new features
5. **Documentation**: Update docs if needed

### Review Process
1. Maintainers will review your PR
2. Address any feedback
3. Once approved, your PR will be merged

## Questions?

Feel free to open an issue for:
- Bug reports
- Feature requests
- Questions about contributing

Thank you for contributing! 🎉
