@echo off
setlocal EnableExtensions EnableDelayedExpansion

set "ROOT=%~dp0"

set "BGFX_CMAKE=%ROOT%external\bgfx.cmake"
set "SHADERC=%BGFX_CMAKE%\cmake\bgfx\Debug\shaderc.exe"

set "BGFX=%ROOT%build\_deps\bgfx-src"
set "BX=%ROOT%build\_deps\bx-src"

set "INPUT=%ROOT%in"
set "OUTPUT=%ROOT%out"

set "ERRORS=0"
set "COUNT=0"

if not exist "%SHADERC%" (
    echo ERROR: shaderc.exe introuvable.
    echo Chemin : %SHADERC%
    exit /b 1
)

if not exist "%INPUT%\" (
    echo ERROR: dossier in introuvable.
    exit /b 1
)

if not exist "%BGFX%\src\bgfx_shader.sh" (
    echo ERROR: bgfx_shader.sh introuvable.
    echo Chemin : %BGFX%\src\bgfx_shader.sh
    exit /b 1
)

if not exist "%BX%\include\bx\config.h" (
    echo ERROR: headers BX introuvables.
    echo Chemin : %BX%\include\bx\config.h
    exit /b 1
)

for /r "%INPUT%" %%F in (*.sc) do (
    set "NAME=%%~nxF"
    set "TYPE="

    if /i "!NAME:~-6!"==".vs.sc" set "TYPE=vertex"
    if /i "!NAME:~-6!"==".fs.sc" set "TYPE=fragment"
    if /i "!NAME:~-6!"==".cs.sc" set "TYPE=compute"

    if /i "!NAME:~0,3!"=="vs_" set "TYPE=vertex"
    if /i "!NAME:~0,3!"=="fs_" set "TYPE=fragment"
    if /i "!NAME:~0,3!"=="cs_" set "TYPE=compute"

    if defined TYPE (
        set /a COUNT+=1

        set "REL=%%~dpF"
        set "REL=!REL:%INPUT%\=!"
        set "DEST=%OUTPUT%\!REL!"
        set "OUTFILE=!NAME:.sc=.bin!"

        if not exist "!DEST!" mkdir "!DEST!"

        echo.
        echo [!TYPE!] %%~nxF

        "%SHADERC%" ^
            -f "%%F" ^
            -o "!DEST!!OUTFILE!" ^
            -i "%BGFX%\src" ^
            -i "%BGFX%\examples\common" ^
            -i "%BX%\include" ^
            --type !TYPE! ^
            --platform windows ^
            -p spirv

        if errorlevel 1 (
            set "ERRORS=1"
            echo ERROR: %%~nxF
        )
    )
)

echo.

if "!COUNT!"=="0" goto :NO_SHADERS
if "!ERRORS!"=="1" goto :FAILED

echo Compilation terminee : !COUNT! shaders.
echo Sortie : %OUTPUT%
exit /b 0

:NO_SHADERS
echo ERROR: Aucun shader compatible trouve.
exit /b 1

:FAILED
echo Des erreurs sont survenues.
exit /b 1