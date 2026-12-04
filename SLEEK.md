# SumatraPDF 3.5.2, Sleek Graphite build

This branch is SumatraPDF 3.5.2 (tag `3.5.2rel`) with one change: the built-in
**Dark** theme is restyled in a graphite palette. Nothing else differs from the
official 3.5.2 release. The Light and Darker themes are unchanged.

TeXLib-Installer offers this build with `-ThemedSumatraPDF`, or with the
"Use the dark-themed SumatraPDF" box under **Advanced** in its window.

## What changes in the Dark theme

| Surface | Color |
|---|---|
| Canvas around the pages | `#121318` |
| Title bar and tab strip | `#16171c` |
| Toolbar, sidebar, active tab | `#1c1e24` |
| Find and Page boxes | `#262931` |
| Pages (when `InvertColors = true`) | `#1f2128`, text `#d5d8df` |
| Links and highlights | `#7aa2f7` |

- **Scrollbars and trees:** dark Windows scrollbars on the canvas, and dark,
  borderless table-of-contents and favorites trees. These use the uxtheme
  calls that Explorer and Notepad++ use (Windows 10 1809 and later).
- **Title bar:** dark caption buttons; on Windows 11, a dark window border.
- **Tabs:** the active tab has the toolbar's color; inactive tabs sit on the
  darker title bar with dimmed text.
- **Toolbar boxes:** the Find and Page boxes are flat fields instead of white
  outlined boxes.
- **Sidebar splitter:** a dark hairline instead of the light-gray bar.

The source changes are in `src/Theme.cpp`, `src/Theme.h`, `src/SumatraPDF.cpp`,
`src/MainWindow.cpp`, `src/Toolbar.cpp`, `src/Caption.cpp` and
`src/wingui/WinGui.cpp`. Run `git diff 3.5.2rel` to see them.

## Build

With the Visual Studio 2022 C++ Build Tools installed, from a PowerShell prompt
at the repository root:

```powershell
$env:_CL_ = "/WX-"
& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" vs2022\SumatraPDF.sln /t:SumatraPDF /p:Configuration=Release /p:Platform=x64 /m
```

The output is `out\rel64\SumatraPDF.exe`. Newer MSVC releases (17.14 and
later) raise warnings in the bundled dav1d and MuPDF sources that the project
treats as errors; `_CL_=/WX-` turns that off without editing the projects.

## License

SumatraPDF is licensed under GPLv3 (see `COPYING`); these changes are too.
