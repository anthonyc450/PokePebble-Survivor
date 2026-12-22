# Encode the Kanto region tiles from the supplied PokéTide archive.
param([string]$Archive = 'D:\poketide-main.zip')
Add-Type -AssemblyName System.IO.Compression.FileSystem
Add-Type -AssemblyName System.Drawing
$zip=[IO.Compression.ZipFile]::OpenRead($Archive)
$stream=$zip.GetEntry('poketide-main/assets/regions/kanto.png').Open()
$map=[Drawing.Bitmap]::new($stream)
function Export-ReefTile($name,$x,$y,$w,$h,$scale){
 $data = [Collections.Generic.List[int]]::new()
 for($j=0;$j -lt $h;$j++){
  for($i=0;$i -lt $w;$i++){
   $p=$map.GetPixel(($x+$i*$scale),($y+$j*$scale))
   $v=0
   if($name -eq 'bank' -and $p.B -gt $p.G){ $v=if($p.R -gt 105){10}else{9} }
   elseif($p.B -gt $p.G){ $v=if($p.R -gt 125){8}elseif($p.R -gt 65){7}else{6} }
   elseif($p.R -gt $p.G){ $v=if($p.R -gt 57){5}else{1} }
   elseif($p.G -lt 33){ $v=1 }
   elseif($p.G -lt 79){ $v=2 }
   elseif($p.G -ge 146){ $v=4 }
   elseif($p.G -ge 131){ $v=3 }
   $data.Add($v)
  }
 }
 "static const unsigned char "+$name+"[]={"+$w+","+$h+","+($data -join ',')+"};"
}
@(
 '// Pebble terrain tiles from the supplied PokeTide Kanto region.'
 Export-ReefTile oak 13 7 19 27 3
 Export-ReefTile tuft 214 55 14 12 3
 Export-ReefTile stone 402 248 15 11 3
 Export-ReefTile bank 1 188 11 31 2
) | Set-Content -Encoding Ascii "$PSScriptRoot/src/c/terrain.h"
$map.Dispose()
$stream.Dispose()
$zip.Dispose()
