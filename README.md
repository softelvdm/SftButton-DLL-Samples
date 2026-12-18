# SftButton/DLL Samples

C and C++/MFC sample projects for **SftButton/DLL 3.0**, a Win32 button control that replaces the standard push button, check box and dropdown button, for applications written in C, C++ and MFC.

![SftButton/DLL buttons: push buttons with images, a split button, toggle buttons and gradient backgrounds](images/sftbutton-dll.png)

**[Product page and free trial](https://softelvdm.com/Store/Product-Detail/Name/SftButton%20DLL%203%200?ProductId=3130)** · **[Documentation](https://softelvdm.com/Documentation/SftButton%20DLL%203%200)**

## What SftButton/DLL does

- Push button, toggle (check box) and dropdown button behavior, with an optional dropdown arrow in four styles and its own click notifications
- Backgrounds in a solid color or a gradient for each state (normal, focus, hover) and three border styles
- Two image layers and background pictures, each with images for normal, hover, pressed and disabled: bitmaps, icons, image lists and GDI+ images
- Single or multi-line text with colors for each state and selectable alignment
- Hover detection, a press animation, anchor-based auto-sizing, focus ring and default-button styling, and right-click, middle-click and double-click notifications
- The SftButton/DLL Wizard designs and tests a button without programming and generates the C or C++/MFC code for it
- Dark mode through `SftButton_SetDarkMode` (`SFTBUTTON_DARKMODE_AUTO` follows the Windows light/dark setting, the default is `SFTBUTTON_DARKMODE_OFF`), Windows High Contrast, Per-Monitor v2 DPI, and UI Automation for screen readers
- C and C++ with Visual Studio, with the MFC classes supplied as source code, for 64-bit, 32-bit and ARM64 applications on Windows 10 and later
- Applications you build with SftButton/DLL ship royalty-free, with only the DLL redistributed

## Samples

| Sample | C | MFC | Shows |
| --- | --- | --- | --- |
| Simple | [C/Simple](C/Simple) | [MFC/Simple](MFC/Simple) | Buttons in a dialog with themes, dark mode and click notifications; the MFC version hosts them through `CSftButton` and `DDX_Control`, with GDI+ images, dropdown clicks and dark mode and theme switches at run time |

The documentation's [Samples](https://softelvdm.com/Documentation/SftButton%20DLL%203%200/Topic/g_samples) topic has a page for each sample.

## Building the samples

1. Install SftButton/DLL from the [product page](https://softelvdm.com/Store/Product-Detail/Name/SftButton%20DLL%203%200?ProductId=3130); the free trial works. Setup installs the product in `C:\Program Files (x86)\Softelvdm\SftButton DLL 3.0`, where the sample projects find its `Include` and `Lib` folders, and installs the DLLs in the Windows system folder, so the samples run as built.
2. Open a sample's `.sln` file in Visual Studio 2022 or later and run it. Each project builds 32-bit (Win32) and 64-bit (x64) applications.

If the product is installed in another folder, set the `SftButtonDLLDir` environment variable to that folder, or change the default in `Directory.Build.props`.

## AI coding assistants

GitHub Copilot, Claude Code and other assistants that support remote MCP servers can search and read the SftButton/DLL documentation through `https://softelvdm.com/mcp` after you sign in once with a softelvdm.com account. The documentation is also published as [llms.txt](https://softelvdm.com/llms.txt).

## License

The sample code in this repository is available under the [MIT License](LICENSE), so you can copy it into your own applications. SftButton/DLL itself is commercial software, licensed under the [Softel vdm License Agreement](https://softelvdm.com/Purchase/License%20Agreement).
