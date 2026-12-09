# Browser demo (experimental)

The WebAssembly build uses the existing C++/Qt Widgets application, not a JavaScript recreation. The Visual Studio solution remains unchanged.

## Deployment
In repository Settings > Pages, select GitHub Actions as the source. Run the Browser demo workflow from the Actions tab if needed. A successful deployment will publish the application at https://jmatt3441.github.io/Nexus-Bank/.

## Demo accounts
Use fictional account 123456 with PIN 4321 or 234567 with PIN 5678. Never enter real personal or banking information.

The browser build uses a temporary virtual filesystem. Reloading the page resets the demonstration; it is not durable banking storage. No server-side accounts or authentication are provided. The single-threaded build avoids cross-origin isolation requirements. Asyncify is enabled for modal dialogs.

## Verification
The build and deployment must succeed before the demo is advertised as working. Test login, registration, deposit, withdrawal, transfer, both transaction histories, and reload behavior in a desktop browser. Windows recovery testing does not establish browser compatibility.
