# Polar alignment on Windows

This snapshot pairs N.I.N.A. 3.2.0.9001, TPPA 2.2.9.0, OAT PA Sync 1.0.2, OATControl 1.3 and the OpenAstroTracker ASCOM 6.6.8.2 build. [SHA256SUMS.txt](SHA256SUMS.txt) lists the five Windows binaries. The PC applications and ASCOM Platform are separate installs.

**Draft 28 still needs measured ALT calibration.** Keep automatic correction off until the new printed drive is validated. The settings here are from the earlier mount.

## What controls motion

TPPA measures the error. OAT PA Sync uses the TPPA controller interface to request an adjustment window, sends the corrections over ASCOM Remote, polls motor status and requests another measurement after settling. The original OATControl file monitor has no exposure handshake. Running both can produce duplicate corrections.

1. Configure ASCOM Remote to share OpenAstroTracker as telescope 0 on 127.0.0.1 port 11111. The plugin uses the driver's serial pass-through action. Only the driver opens the mount COM port during alignment.
2. In OATControl settings disable both N.I.N.A. TPPA monitoring and SharpCap monitoring. Enable both ALT and AZ correction inversion settings, save and restart. This build checks those specific settings and uses fixed correction signs.
3. Create the folder `%USERPROFILE%\Documents\TelescopeStartup` for the exclusive motion lock. Only programs that honor this lock are coordinated. Avoid other slews during alignment.
4. With N.I.N.A. closed, use one copy of each plugin under `%LOCALAPPDATA%\NINA\Plugins\3.0.0`. Put [NINA.Plugins.PolarAlignment.dll](OatPaSync/TPPA/NINA.Plugins.PolarAlignment.dll) in `Three Point Polar Alignment`. Put [OatPaSync.dll](OatPaSync/OatPaSync.dll) and [OatPaSync.json](OatPaSync/OatPaSync.json) together in `OAT PA Sync`.
5. In TPPA select **OAT PA Sync** as the Polar Alignment System. The original setup uses a positive tolerance of 0.5 arcminute and Auto pause off. Confirm the selected controller before starting.

The JSON applies 55% of the measured error, caps each axis at 15 arcminutes per adjustment, waits for 1.5 seconds of stillness and limits the session to 20 corrections. The controller can detect reported motor activity. It cannot detect a slipping coupler or prove that a leg or axis moved the requested distance.

## Driver and viewer repair

[ASCOM](ASCOM) contains the paired local 6.6.8.2 server and telescope library based on [OpenAstroTech's desktop project](https://github.com/OpenAstroTech/OpenAstroTracker-Desktop). The modified pair is included with permission reported by the project owner. The [upstream notice](ASCOM/CreativeCommons.txt) is retained. These files are a snapshot for an existing registered driver installation, not a standalone installer. Do not mix server and library versions. After a communications loss check the physical position before resuming. Reconnection cannot establish the outcome of an interrupted move.

[AvalonEdit](AvalonEdit) contains the [MIT-licensed editor](AvalonEdit/LICENSE.txt) from [AvalonEdit 6.3.0.90](https://www.nuget.org/packages/AvalonEdit/6.3.0.90). The optional repair script checks the DLL hash and copies it into the default OATControl installation only if absent. It requires administrator rights with OATControl closed.

## Build and test the controller

Use the .NET 8 SDK and N.I.N.A. installed at the path in the two project files. From the repository root run the offline suite with OAT_VERIFY unset.

```powershell
dotnet run --project software/OatPaSync/Tests/Tests.csproj -c Release
```

The suite loads the actual TPPA assembly and simulates motion and communication failures. It does not verify a sky alignment. The [TPPA source](https://github.com/isbeorn/nina.plugin.polaralignment) is distributed under [MPL 2.0](OatPaSync/TPPA/LICENSE.txt). Use the 2.2.9.0 revision. The custom controller is separate in [Plugin.cs](OatPaSync/Plugin.cs) and [Mount.cs](OatPaSync/Mount.cs).
