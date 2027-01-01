# Serial firmware uploader

For the round ESP32-C3 touchscreen use the [C3 update guide](C3.md) and `Update-Screen.ps1`. The XIAO display option is for the SAMD21 only.


The ESP32 handles updates inside the running mount firmware. It starts at 19,200 baud and can negotiate 460,800 for supported transfers. The mount image goes into the spare application slot. A display update goes through the ESP32 to the XIAO over I²C. The resident XIAO program must already be installed.

## Pair a new controller once

For a **new build only**, obtain the ESP32 base MAC from the direct USB programming tool. In Windows PowerShell from this folder run `.\Pair.ps1` and enter the 12 hexadecimal digits without separators. This creates a P-256 signing key in the current Windows user's key store and writes two ignored files, `LocalBoard.cs` and `../esp32/src/UpdateKey.h`. The controller checks its own identity and the signature. The signing key stays in Windows.

Keep the pairing files and access to the original Windows account. Creating a different key will not authorize updates on an already paired board. If pairing is lost, direct programming is required. Do not run pairing to update an existing mount. No production key, personal board ID, signed package or pre-paired executable is provided.

## Build in Windows PowerShell

Build.ps1 uses the .NET Framework and the .NET 8.0.428 SDK under the user's local Microsoft directory. Adjust the SDK location in Build.ps1 if necessary. Run from this folder.

```powershell
.\Build.ps1
pio run -d ../esp32 -e paired
pio run -d ../xiao -e xiao_left   # Use xiao_right for the right housing
```

For the initial installation use direct USB programming for the **paired** ESP32 and the [matching XIAO resident program](../README.md#choose-the-screen-side). The unpaired ESP32 build cannot accept packages. Never use the remote XIAO image as its resident program.

## Package subsequent updates

After building the updated paired ESP32 image, run `.\PackageTool.exe build` to produce `OAE-V1.oae`. For display updates, run `.\Build.ps1` once after updating the packaging tool. Keep your existing pairing. From this folder choose one matching pair of commands.

```powershell
# Left housing
pio run -d ../xiao -e remote_left
.\PackageTool.exe display left

# Right housing
pio run -d ../xiao -e remote_right
.\PackageTool.exe display right
```

Choose `XIAO-Level-left.oae` or `XIAO-Level-right.oae` in the manager. Each command reads only the matching remote build and runs simulated transfers before writing the signed package. The original `remote` build with `.\PackageTool.exe display` still produces `XIAO-Level.oae` for the left layout. A remote update leaves the resident USB recovery image in its original orientation.

Park the mount, close imaging and control applications, disconnect Stellarium and isolate motor power while keeping USB and controller power stable. Open `OAEFirmwareManager.exe`, choose the mount COM port and matching package, and follow the verification prompts. The manager expects the local ASCOM Remote configuration described in the [Windows guide](../../software/README.md). A reboot can enable the drivers. Verify the parked state and physical reference before resuming operation.
