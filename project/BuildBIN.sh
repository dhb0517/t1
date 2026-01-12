#!/bin/bash

if [ -e tmp ]; then
files=$(ls tmp)
for f in $files
do
	ff=$(cat tmp/$f)
	mv -f $ff.bak $ff
done
rm -rf tmp
fi

cp  ./Obj/*.elf project.elf
cp  ./Lst/*.map project.map
cp  ./Obj/*.ihex project.hex

[ -e parameter.bincfg ] && cp -f parameter.bincfg parameter.cfg
[ -e parameter_ui.setcfg ] && cp -f parameter_ui.setcfg parameter_ui.cfg
[ -e ../../../../tools/makecode/BinScript.exe ] && cp -f ../../../../tools/makecode/BinScript.exe BinScript.exe
[ -e ../../../../tools/makecode/crc.exe ] && cp -f ../../../../tools/makecode/crc.exe crc.exe
[ -e ../../../../tools/makecode/makecode.exe ] && cp -f ../../../../tools/makecode/makecode.exe makecode.exe


[ ! -f loader.bin ] && cp ../../../../sdk/chip/txw81x/loader.bin loader.bin


BinScript.exe BinScript.BinScript
makecode.exe

#crc.exe crc.ini
#BinScript.exe BinScript_Bin2Hex.BinScript

