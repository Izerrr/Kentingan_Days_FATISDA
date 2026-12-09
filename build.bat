@echo off
echo ============================================================
echo   Building Kentingan Days: The FATISDA Chronicles (C99)
echo ============================================================
gcc -Wall -Wextra -std=c99 src/main.c src/utils.c src/storage.c src/story_events.c src/campus_modules.c src/town_modules.c -o kentingan_days.exe -lm
if %errorlevel% neq 0 (
    echo [ERROR] Kompilasi gagal!
    pause
    exit /b %errorlevel%
)
echo [OK] Kompilasi berhasil! Menjalankan program...
echo.
kentingan_days.exe
