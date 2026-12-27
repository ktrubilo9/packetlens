# Contributing to PacketLens

Thank you for helping improve PacketLens. This page covers how to go from an open issue to a merged pull request.

For setup commands and how to run tests or the fuzzer, see [docs/building.md](docs/building.md) and [docs/development.md](docs/development.md).

## Before you start

1. Pick an [open issue](https://github.com/ktrubilo9/packetlens/issues) or open a new one with a template in `.github/ISSUE_TEMPLATE/`.
2. Leave a comment before you start so two people do not work on the same change. Questions and draft pull requests are welcome.

## Capture data rule

Use **only synthetic or public captures** in issues, tests, fixtures, and pull requests.
Never attach or commit captures that contain real user or subscriber data.

## Making a change

1. Fork the repository and create a branch from `main`.
2. Build and test following [docs/building.md](docs/building.md) and [docs/development.md](docs/development.md).
3. Keep **one topic per pull request**. Avoid unrelated formatting changes or refactors outside the issue's scope.
4. Add or update tests for behavior changes. Tests use Catch2 and synthetic packet data.
5. Update your branch from `main` before opening or finalizing the pull request. In a fork, `origin` is usually your fork, so use the main repository as `upstream`:

   ```sh
   git remote add upstream https://github.com/ktrubilo9/packetlens.git
   git fetch upstream
   git merge upstream/main
   ```
6. Check your own diff with `git diff` and `git diff --check` before pushing to make sure there are no stray files, debug output, or accidental edits.

## Opening a pull request

- Reference the issue you are closing (for example, `Closes #123`).
- Briefly explain what changed and why.
- Report which checks you ran locally (and note anything you could not run).
- CI builds with GCC and Clang and runs tests with AddressSanitizer and UndefinedBehaviorSanitizer, plus short fuzzing runs. Wait for checks to pass and address review feedback on the same branch.

## License

By contributing, you agree that your contributions will be licensed under the [MIT License](LICENSE).
