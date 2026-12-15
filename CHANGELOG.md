# Changelog

All notable changes to HAMNEHAN are documented in this file.

This project follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and adheres to Semantic Versioning principles where applicable.

## [0.3.2-alpha.1] - 2026-12-15

### Fixed
- Reject input lines containing NUL bytes instead of silently truncating them at first NUL.
- Discard the remainder of a rejected line so the next line is read cleanly.
- Keep the shell operational after rejecting a line with a NUL byte.

### Added
- `PLATFORM_INVALID_INPUT` status code for invalid input lines.

### Tests
- Added integration tests for NUL bytes in the middle of a line and immediately before EOF.
 
## [0.3.1-alpha.1] - 2026-12-13

### Fixed
- Reject commands exceeding the maximum argument limit.
- Prevent silent truncation of command arguments.
- Keep the shell operational after rejecting commands with too many arguments.

### Tests
- Updated shell unit tests.
- Added integration tests for excessive arguments.
- Added tests to verify shell recovery after rejected commands.

## [0.3.0-alpha.1]

### Added
- Initial command system.
- Shell implementation.
- Linux platform backend.
- Basic command execution.
- Unit and integration testing framework.
