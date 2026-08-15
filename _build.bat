@echo off
setlocal
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b %errorlevel%

cl /nologo /O2 /EHsc /W4 /WX /LD d3d9.cpp /Fod3d9.obj /Fe:d3d9.dll /link /DEF:d3d9.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD KeepBuildings\KeepBuildings.cpp /FoKeepBuildings\KeepBuildings.obj /Fe:KeepBuildings\KeepBuildings.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD InstantDomesticConstruction\InstantDomesticConstruction.cpp /FoInstantDomesticConstruction\InstantDomesticConstruction.obj /Fe:InstantDomesticConstruction\InstantDomesticConstruction.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD LuBuArsenal\LuBuArsenal.cpp /FoLuBuArsenal\LuBuArsenal.obj /Fe:LuBuArsenal\LuBuArsenal.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%

del /q d3d9.obj d3d9.exp d3d9.lib 2>nul
del /q KeepBuildings\KeepBuildings.obj KeepBuildings\KeepBuildings.exp KeepBuildings\KeepBuildings.lib 2>nul
del /q InstantDomesticConstruction\InstantDomesticConstruction.obj InstantDomesticConstruction\InstantDomesticConstruction.exp InstantDomesticConstruction\InstantDomesticConstruction.lib 2>nul
del /q LuBuArsenal\LuBuArsenal.obj LuBuArsenal\LuBuArsenal.exp LuBuArsenal\LuBuArsenal.lib 2>nul
echo All GameTweaks binaries built successfully.
