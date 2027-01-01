; Snip installer (Inno Setup). Built by .github/workflows/release.yml:
;   ISCC.exe /DVersion=0.3.0 /Odist installer\snip.iss
; It installs for the current user only, so it needs no administrator rights.

#ifndef Version
  #define Version "0.0.0"
#endif

[Setup]
AppId={{8E2D4F61-3A7B-4C95-B0D2-5F1A6C9E7D34}
AppName=Snip
AppVersion={#Version}
AppVerName=Snip {#Version}
AppPublisher=Snip
AppPublisherURL=https://github.com/AbyvargheseMandapathel/snip-editor
AppSupportURL=https://github.com/AbyvargheseMandapathel/snip-editor/issues
DefaultDirName={localappdata}\Programs\Snip
DefaultGroupName=Snip
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
OutputBaseFilename=SnipSetup-{#Version}
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
WizardStyle=modern
SetupIconFile={#SourcePath}\..\assets\snip.ico
UninstallDisplayName=Snip {#Version}
UninstallDisplayIcon={app}\snip.exe

[Tasks]
Name: "desktopicon"; Description: "Create a &desktop shortcut"; GroupDescription: "Shortcuts:"; Flags: unchecked

[Files]
Source: "{#SourcePath}\..\..\dist\snip.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#SourcePath}\..\README.md"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\Snip"; Filename: "{app}\snip.exe"
Name: "{autodesktop}\Snip"; Filename: "{app}\snip.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\snip.exe"; Description: "Start Snip"; Flags: nowait postinstall skipifsilent

[Code]
// Snip draws its pictures and exports with ffmpeg, which it finds on PATH.
function FFmpegPresent(): Boolean;
var
  code: Integer;
begin
  Result := Exec(ExpandConstant('{cmd}'), '/c ffmpeg -version', '', SW_HIDE, ewWaitUntilTerminated, code) and (code = 0);
end;

procedure CurPageChanged(CurPageID: Integer);
begin
  if (CurPageID = wpFinished) and (not FFmpegPresent()) then
    WizardForm.FinishedLabel.Caption := WizardForm.FinishedLabel.Caption + #13#10#13#10 +
      'Snip needs ffmpeg, and it was not found on your PATH. Install it with:' + #13#10 +
      '    winget install Gyan.FFmpeg' + #13#10 +
      'then start Snip again.';
end;
