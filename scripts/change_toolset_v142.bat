@echo off
echo Changing PlatformToolset to v142 (VS 2019)...
powershell -Command "(Get-Content 'DX9-Cheat-Base.vcxproj') | ForEach-Object { $_ -replace 'v143', 'v142' } | Set-Content 'DX9-Cheat-Base.vcxproj'"
echo Done! Now try compiling again.
pause
