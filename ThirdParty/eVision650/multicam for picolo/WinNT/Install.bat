@ECHO OFF
ECHO Eurecard PICOLO - Windows NT 4.0 installation.
ECHO Copyright (C) Euresys S.A., Belgium, 2000.

if NOT %OS%==Windows_NT goto errorOS
ECHO Installing to Windows NT directory: %windir%

net stop multicam

copy multicam.sys %windir%\system32\drivers\multicam.sys
copy multicam32.dll %windir%\system32\multicam32.dll

regini multicam.ini

ECHO MultiCam installation successfully completed.
ECHO Please RESTART the system to complete the installation.

goto finish


:errorOS
ECHO This system is not running Windows NT.

:finish
pause 