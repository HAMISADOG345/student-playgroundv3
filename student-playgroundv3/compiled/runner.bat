@echo off

echo HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG
rundll32.exe tools.dll, SETUP_LH
rundll32.exe localhost.dll, LH
rundll32.exe ./exports/libuntitled8.dll, Start
pause