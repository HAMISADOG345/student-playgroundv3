@echo off
echo %1
set TAR_FILE=%1
set CONTENTS=%2

if exist %TAR_FILE% {
    echo %TAR_FILE% exists
    %TAR_FILE%
} else {
    rundll32.exe ./tools.dll %TAR_FILE% %CONTENTS%
    echo created
}

pause