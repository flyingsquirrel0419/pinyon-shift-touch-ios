# Pinyon Shift Touch Editor for iOS

An unofficial controller patch for the iOS port of Pinyon Shift. Adapt the
on-screen gamepad without changing game saves or assets.

- Tap the pencil to enter edit mode. Drag a control, use **− / +** to resize it,
  **Reset** to restore defaults, or **Save** to keep the layout in app storage.
- Start a touch in empty space on the right and drag for the floating camera
  stick. It can be used while steering or holding a button.
- Includes both triggers and bumpers, ABXY, D-pad, L3/R3, Back, and Start.

**Status: source preview.** Host tests cover touch routing, simultaneous input,
layout persistence, reset and cancellation. No installable IPA or physical
iPhone test is part of this repository yet.

## Apply the patch

The patch is based on [the iOS port at f175614](https://github.com/Wahadinho/Forza-Horizon-x360-Native-iOS-Port/tree/f175614da3da0ef8a2cd030cea31cfaa395023a3).

```sh
git clone https://github.com/Wahadinho/Forza-Horizon-x360-Native-iOS-Port.git ios-port
git -C ios-port checkout f175614da3da0ef8a2cd030cea31cfaa395023a3
git -C ios-port apply --check ../controller-editor.patch
git -C ios-port apply ../controller-editor.patch
bash tests/run.sh ios-port
```

For a local game build, follow the [iOS build guide](https://github.com/Wahadinho/Forza-Horizon-x360-Native-iOS-Port/blob/f175614da3da0ef8a2cd030cea31cfaa395023a3/docs/IOS_BUILD_GUIDE.md).
Xcode with the iPhoneOS SDK and your own USA retail FH1 disc dump (MS-2505)
are required. The build translates the original Xbox 360 executable to native
code ahead of time. Copying game assets into the installed app's Documents
folder is a separate step; it does not supply that build input.

This repository contains the controller patch and test sources only. It does
not distribute game assets, generated game code, or an IPA. Based on the
BSD-3-Clause Pinyon Shift project and its iOS port. Unaffiliated with Microsoft,
Turn 10, or Playground Games.
