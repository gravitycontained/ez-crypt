@echo off
msbuild.exe ez-crypt.vcxproj /property:Configuration=Release /property:Platform=x64

if %ERRORLEVEL% EQU 0 (
	echo [90mbuild succeeded, running...
	echo [97m
	
	xcopy /s /y .\x64\Release\ez-crypt.exe .\ez-crypt.exe
	.\ez-crypt.exe
) else (
	echo [91mBuild failed!
	echo:
	pause
)
