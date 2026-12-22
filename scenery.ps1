param([Parameter(Mandatory)][string]$Archive)
# Encode the supplied region props at the same footprint as the solid terrain.
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
Add-Type -AssemblyName System.Drawing
$zip=[IO.Compression.ZipFile]::OpenRead((Resolve-Path $Archive))
$data=[Collections.Generic.List[byte]]::new()
function Get-PebblePixel([Drawing.Color]$p) {
 if($p.A -lt 95){return 0}
 $r=[Math]::Round($p.R/85);$g=[Math]::Round($p.G/85);$b=[Math]::Round($p.B/85)
 return (192 -bor ([int]$r -shl 4) -bor ([int]$g -shl 2) -bor [int]$b)
}
function Add-Scenery([string]$asset,$x,$y,$w,$h,$width,$height,[scriptblock]$edge=$null){
 $entry=$zip.GetEntry("poketide-main/assets/$asset.png")
 $s=$entry.Open()
 $image=[Drawing.Bitmap]::new($s)
 try {
  $record=[byte[]]::new(477)
  $record[0]=$width;$record[1]=$height
  for($j=0;$j -lt $height;$j++){
   $v=$y+[Math]::Floor(($j+0.5)*$h/$height)
   $a=0;$b=$w-1
   if($edge){
    while($a -le $b -and !(& $edge $image.GetPixel(($x+$a),$v))){$a++}
    while($b -ge $a -and !(& $edge $image.GetPixel(($x+$b),$v))){$b--}
   }
   for($i=0;$i -lt $width;$i++){
    $u=[Math]::Floor(($i+0.5)*$w/$width)
    if($u -lt $a -or $u -gt $b){continue}
    $p=$image.GetPixel(($x+$u),$v)
    if($asset -eq 'regions/alola' -and $p.R -gt 180){continue}
    $value=Get-PebblePixel $p
    if($edge -and ($u-$a -lt 2 -or $b-$u -lt 2)){$value=192}
    $record[2+$j*$width+$i]=$value
   }
  }
  if(!($record[2..476] -gt 0)){throw "Empty prop $asset"}
  $data.AddRange($record)
 }finally{$image.Dispose();$s.Dispose()}
}
try{
 Add-Scenery regions/kanto 525 200 56 78 19 25 { param($p) $p.G -lt 65 }
 Add-Scenery regions/johto 144 306 48 66 17 24 { param($p) $p.R -lt 90 }
 Add-Scenery regions/hoenn 493 296 56 78 19 25 { param($p) $p.G -lt 65 }
 Add-Scenery regions/sinnoh 119 10 36 74 15 25 { param($p) $p.R -lt 110 }
 Add-Scenery regions/unova 635 44 28 72 12 25 { param($p) $p.R -lt 90 }
 Add-Scenery regions/kalos 145 306 46 66 17 24 { param($p) $p.R -lt 70 }
 Add-Scenery regions/alola 525 210 58 66 19 24 { param($p) $p.R -lt 130 }
 Add-Scenery regions/galar 309 138 36 74 15 25 { param($p) $p.R -lt 70 }
 Add-Scenery regions/paldea 113 8 47 78 16 25 { param($p) $p.B -gt $p.R+12 }
 Add-Scenery regions/kanto 403 248 42 32 15 11 { param($p) $p.B -ge $p.G -and $p.R -lt 90 }
 Add-Scenery objects/altar-challenge 0 0 32 32 16 16
 Add-Scenery objects/altar-challenge-on 0 0 32 32 16 16
 Add-Scenery objects/gold-chest 0 0 32 32 16 16
 Add-Scenery objects/altar-summon-on 0 0 32 32 16 16
 [IO.File]::WriteAllBytes((Join-Path $PSScriptRoot 'resources/scenery.bin'),$data.ToArray())
 "$($data.Count / 477) scenery records"
}finally{$zip.Dispose()}
