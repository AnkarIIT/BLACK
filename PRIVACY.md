# Privacy Policy

_Last updated: 2026-12-04_

BLACK is a local-first desktop browser. This policy describes how BLACK handles data in the current project implementation.

## Data Handling

- **Local-first by default.** BLACK does not require a cloud account and does not include built-in telemetry or cloud sync.
- **Local browser data.** Bookmarks, history, settings, session data, downloads metadata, and similar browser data are stored locally on your device.
- **Encrypted local stores.** Passwords, service tokens, and permission choices are stored locally in encrypted form where supported by the implementation (`VaultCrypto`, platform-backed protection where available).
- **Private/Incognito windows.** Private browsing uses a separate profile and is intended not to persist normal session data after the window closes.

## Network Connections

BLACK may connect to the internet when you request it, including:

- Websites and resources you navigate to.
- Update checks, if enabled/configured by the application build.
- OAuth/service connections you explicitly configure and initiate.
- Safe Browsing or other security features as implemented by the application and its dependencies.

Third-party websites and services you use through BLACK have their own privacy policies and terms.

## Optional OAuth / Service Integrations

If you configure OAuth providers in `oauth.json`, BLACK uses those credentials only to perform the authentication flows you initiate. Tokens are stored locally. Do not commit real client secrets to public repositories.

## User Controls

You can manage privacy-related behavior from browser settings, including tracker blocking, cookie controls, HTTPS-first behavior, and clearing browsing data where available.

## Changes

This policy may be updated as the project evolves. The latest version in this repository is the authoritative project document.