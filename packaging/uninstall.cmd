@echo off
rem Removes DLSS-IV (FusionFix package). Run it from the DLSSIV folder next to GTAIV.exe, with the game closed.
setlocal
cd /d "%~dp0.."
if not exist "GTAIV.exe" if not exist "EFLC.exe" (
  echo This file must stay in the DLSSIV folder next to GTAIV.exe. Nothing was removed.
  pause
  exit /b 1
)
tasklist /fi "imagename eq GTAIV.exe" 2>nul | find /i "GTAIV.exe" >nul && (
  echo Close GTA IV first. Nothing was removed.
  pause
  exit /b 1
)
del /q "plugins\DLSS-IV.asi" "plugins\DLSS-IV.cfg" 2>nul
del /q "DLSS-IV.log" "DLSS-IV-WARNINGS.txt" "DLSS-IV-DID-NOT-START.txt" 2>nul
echo DLSS-IV removed. FusionFix was not touched.
rem the folder this script is in goes last: (goto) ends the script first, so cmd does not read a deleted file
endlocal & cd /d "%~dp0.." & (goto) 2>nul & rmdir /s /q "%~dp0"
