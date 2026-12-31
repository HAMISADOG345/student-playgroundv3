@echo off

echo HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG HAMISADOG
rundll32.exe tools.dll, SETUP_LH
if exist site/student-playground.html {

} else {
    rundll32.exe tools.dll, DOWNLOAD https://github.com/HAMISADOG345/game/blob/main/student-playground.html
}
echo eaglercraft server at: wss://mc.dssx.us
start "" "https://127.0.0.1:8080"
rundll32.exe localhost.dll, LH
rundll32.exe ./exports/libuntitled8.dll, Start
pause