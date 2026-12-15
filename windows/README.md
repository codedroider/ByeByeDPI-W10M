# ByeByeDPI for Windows 10 Mobile

The UWP app targets Windows 10 Mobile (ARM, minimum build 14393) and embeds the existing ByeDPI C engine. It starts a SOCKS4/5 listener on `0.0.0.0:1080`; the engine strategy is configurable in the app.

Windows 10 Mobile does not expose Android's `VpnService` equivalent to ordinary UWP apps, so this port does not tunnel or transparently redirect all device traffic. The proxy intentionally listens on all interfaces to allow local-IP connections despite UWP loopback restrictions. It is unauthenticated; use it only on a trusted network.

The app requests an `ExtendedExecutionSession` with reason `Unspecified` and plays a looping silent WAV using a background-capable `MediaPlayer` to keep the proxy available while minimized. Windows can still revoke extended execution, and background audio may be stopped by system policy.

Build `ByeByeDPI.Mobile.sln` in Visual Studio with the UWP workload and the ARM toolchain, or run the **Build Windows 10 Mobile APPX** workflow. The workflow signs the package with an ephemeral self-signed certificate and uploads both the `.appx` and `.cer`. Trust the certificate on the phone before sideloading the package. This is a development build, not a Store-signed release.
