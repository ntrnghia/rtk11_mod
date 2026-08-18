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
cl /nologo /O2 /EHsc /W4 /WX /LD RecruitWithoutPenalties\RecruitWithoutPenalties.cpp /FoRecruitWithoutPenalties\RecruitWithoutPenalties.obj /Fe:RecruitWithoutPenalties\RecruitWithoutPenalties.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD OneAPRewards\OneAPRewards.cpp /FoOneAPRewards\OneAPRewards.obj /Fe:OneAPRewards\OneAPRewards.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD ExpandedResourceLimits\ExpandedResourceLimits.cpp /FoExpandedResourceLimits\ExpandedResourceLimits.obj /Fe:ExpandedResourceLimits\ExpandedResourceLimits.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD CombinedCaptureResources\CombinedCaptureResources.cpp /FoCombinedCaptureResources\CombinedCaptureResources.obj /Fe:CombinedCaptureResources\CombinedCaptureResources.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD ClaimEliminatedForceBases\ClaimEliminatedForceBases.cpp /FoClaimEliminatedForceBases\ClaimEliminatedForceBases.obj /Fe:ClaimEliminatedForceBases\ClaimEliminatedForceBases.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD FullUnitLoot\FullUnitLoot.cpp /FoFullUnitLoot\FullUnitLoot.obj /Fe:FullUnitLoot\FullUnitLoot.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD EnhancedContinuousAttack\EnhancedContinuousAttack.cpp /FoEnhancedContinuousAttack\EnhancedContinuousAttack.obj /Fe:EnhancedContinuousAttack\EnhancedContinuousAttack.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%
cl /nologo /O2 /EHsc /W4 /WX /LD ExpandedMeleeTactics\ExpandedMeleeTactics.cpp /FoExpandedMeleeTactics\ExpandedMeleeTactics.obj /Fe:ExpandedMeleeTactics\ExpandedMeleeTactics.dll /link /DEF:Plugin.def
if errorlevel 1 exit /b %errorlevel%

del /q d3d9.obj d3d9.exp d3d9.lib 2>nul
del /q KeepBuildings\KeepBuildings.obj KeepBuildings\KeepBuildings.exp KeepBuildings\KeepBuildings.lib 2>nul
del /q InstantDomesticConstruction\InstantDomesticConstruction.obj InstantDomesticConstruction\InstantDomesticConstruction.exp InstantDomesticConstruction\InstantDomesticConstruction.lib 2>nul
del /q LuBuArsenal\LuBuArsenal.obj LuBuArsenal\LuBuArsenal.exp LuBuArsenal\LuBuArsenal.lib 2>nul
del /q RecruitWithoutPenalties\RecruitWithoutPenalties.obj RecruitWithoutPenalties\RecruitWithoutPenalties.exp RecruitWithoutPenalties\RecruitWithoutPenalties.lib 2>nul
del /q OneAPRewards\OneAPRewards.obj OneAPRewards\OneAPRewards.exp OneAPRewards\OneAPRewards.lib 2>nul
del /q ExpandedResourceLimits\ExpandedResourceLimits.obj ExpandedResourceLimits\ExpandedResourceLimits.exp ExpandedResourceLimits\ExpandedResourceLimits.lib 2>nul
del /q CombinedCaptureResources\CombinedCaptureResources.obj CombinedCaptureResources\CombinedCaptureResources.exp CombinedCaptureResources\CombinedCaptureResources.lib 2>nul
del /q ClaimEliminatedForceBases\ClaimEliminatedForceBases.obj ClaimEliminatedForceBases\ClaimEliminatedForceBases.exp ClaimEliminatedForceBases\ClaimEliminatedForceBases.lib 2>nul
del /q FullUnitLoot\FullUnitLoot.obj FullUnitLoot\FullUnitLoot.exp FullUnitLoot\FullUnitLoot.lib 2>nul
del /q EnhancedContinuousAttack\EnhancedContinuousAttack.obj EnhancedContinuousAttack\EnhancedContinuousAttack.exp EnhancedContinuousAttack\EnhancedContinuousAttack.lib 2>nul
del /q ExpandedMeleeTactics\ExpandedMeleeTactics.obj ExpandedMeleeTactics\ExpandedMeleeTactics.exp ExpandedMeleeTactics\ExpandedMeleeTactics.lib 2>nul
echo All GameTweaks binaries built successfully.
