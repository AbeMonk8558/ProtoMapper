@echo off

setlocal


rem Changes the path env. variable so that Visual Studio tools can be used (lib in this case)

echo Setting local path...
path=%PATH%;C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.34.31933\bin\Hostx64\x64

echo Setting project directory...
set proj_dir=/mnt/c/Users/alexa/Documents/CodingProjects/ProtoMapper/CartogramGenerator/

echo Copying DLL file to project...
wsl cp ~/cartogram/contrived_libs/test1/test1.dll %PROJ_DIR%

echo Copying DEF file to project...
wsl cp ~/cartogram/contrived_libs/test1/test1.def %PROJ_DIR%


echo Generating import library...
lib /DEF:test1.def /OUT:test1.lib /MACHINE:x64

echo Copying DLL and EXP files to build directory...
copy .\test1.dll ..\Build\x64\Debug\
copy .\test1.exp ..\Build\x64\Debug\

endlocal