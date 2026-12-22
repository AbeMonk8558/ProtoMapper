@echo off

setlocal


rem Changes the path env. variable so that Visual Studio tools can be used (lib in this case)

echo Setting local path...
path=%PATH%;C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.34.31933\bin\Hostx64\x64

echo Setting project directory...
set proj_dir=/mnt/c/Users/alexa/Documents/CodingProjects/ProtoMapper/CartogramGenerator/

echo Copying DLL file to project...
wsl cp ~/cartogram/go_cart_lib/build/lib/cgen.dll %PROJ_DIR%

echo Copying DEF file to project...
wsl cp ~/cartogram/go_cart_lib/build/lib/cgen.def %PROJ_DIR%

echo Copying API header file to project...
wsl cp ~/cartogram/go_cart_lib/build/lib/cgen_api.h %PROJ_DIR%


echo Generating import library...
lib /DEF:cgen.def /OUT:cgen.lib /MACHINE:x64

echo Copying DLL and EXP files to build directory...
copy .\cgen.dll ..\Build\x64\Debug\
copy .\cgen.exp ..\Build\x64\Debug\

endlocal