Unicode true
RequestExecutionLevel user
SilentInstall silent
AutoCloseWindow true
SetCompressor /SOLID lzma
!include FileFunc.nsh
!define Version "2026.12.25.03"
!ifndef ARCH
  !define ARCH "x64"
!endif
!if "${ARCH}" == "x86"
  !define BIN_DIR "..\bin"
!else if "${ARCH}" == "x64"
  !define BIN_DIR "..\bin64"
!else
  !error "Portable launcher supports x64 or x86"
!endif
!ifndef OUT_FILE
  !define OUT_FILE "..\..\..\Notepad++_v${Version}_Portable_${ARCH}.exe"
!endif
Name "Notepad++ v${Version}"
OutFile "${OUT_FILE}"
Icon "..\src\icons\npp.ico"
VIProductVersion "2026.12.25.3"
VIAddVersionKey "ProductName" "Notepad++"
VIAddVersionKey "ProductVersion" "${Version}"
VIAddVersionKey "FileDescription" "ReCodera-AI Notepad++ Developer Studio Portable ${ARCH}"
VIAddVersionKey "FileVersion" "${Version}"
VIAddVersionKey "LegalCopyright" "Notepad++ contributors"

Section
  ; Preserve relative document paths and release the last extraction directory.
  GetFullPathName $1 "."
  InitPluginsDir
  SetOutPath "$PLUGINSDIR"
  File "${BIN_DIR}\notepad++.exe"
  File "..\src\langs.model.xml"
  File "..\src\stylers.model.xml"
  File "..\src\tabContextMenu_example.xml"
  File "..\src\toolbarButtonsConf_example.xml"
  File "..\bin\change.log"
  File "..\bin\readme.txt"
  File /oname=license.txt "..\..\LICENSE"
  File "xml4Config\doLocalConf.xml"
  File "xml4Config\disableNppAutoUpdate.xml"
  SetOutPath "$PLUGINSDIR\localization"
  File "nativeLang\*.xml"
  SetOutPath "$PLUGINSDIR\autoCompletion"
  File "APIs\*.xml"
  SetOutPath "$PLUGINSDIR\themes"
  File "themes\*.xml"
  SetOutPath "$PLUGINSDIR\functionList"
  File "functionList\*.xml"
  SetOutPath "$PLUGINSDIR\userDefineLangs"
  File "..\bin\userDefineLangs\*.xml"
  ${GetParameters} $0
  SetOutPath "$1"
  ClearErrors
  ExecWait '"$PLUGINSDIR\notepad++.exe" -multiInst -nosession $0' $2
  IfErrors failed
  SetErrorLevel $2
  Quit
failed:
  MessageBox MB_ICONSTOP "Unable to start Notepad++ Portable."
  SetErrorLevel 1
SectionEnd
