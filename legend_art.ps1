param([Parameter(Mandatory)][string]$Archive)
# Compile the original row-major PokeTide sheets to 16x16 4-bit watch frames.
# Sheet order and sample counts match legend_view.h. Keep the PixelFX license.
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
Add-Type -AssemblyName System.Drawing
$zip=[IO.Compression.ZipFile]::OpenRead((Resolve-Path $Archive))
$palettes=[Collections.Generic.List[byte]]::new()
$frames=[Collections.Generic.List[byte]]::new()
try {
 $reader=[IO.StreamReader]::new($zip.GetEntry('poketide-main/js/data/vfx-sheets.js').Open())
 try { $spec=($reader.ReadToEnd().Split('=')[-1].Trim(" ;$([char]10)$([char]13)") | ConvertFrom-Json) }
 finally { $reader.Dispose() }
 $samples=[ordered]@{
  's3-boss-slam'=1,4,7,10,13,16,19
  's3-boss-firework'=2,5,8,11,14,17,20
  's3-hit-fire'=0,1,2,3
  's3-hit-water'=0,1,2,3
  's3-hit-grass'=0,1,2,3
  'darkburst'=4,7,10,13,16,19,22
  'zap'=0,2,4,6,9
 }
 foreach($key in $samples.Keys){
  $s=$spec.$key
  $stream=$zip.GetEntry("poketide-main/"+$s.src).Open()
  $bitmap=[Drawing.Bitmap]::new($stream)
  $tile=[Drawing.Bitmap]::new(16,16)
  $gfx=[Drawing.Graphics]::FromImage($tile)
  $gfx.InterpolationMode=[Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
  $gfx.PixelOffsetMode=[Drawing.Drawing2D.PixelOffsetMode]::Half
  $colors=[Collections.Generic.List[int]]::new()
  $counts=[int[]]::new(256)
  try {
   $scale=16.0/[Math]::Max([int]$s.w,[int]$s.h)
   $w=[int]($s.w*$scale); $h=[int]($s.h*$scale)
   $dest=[Drawing.Rectangle]::new([int]((16-$w)/2),[int]((16-$h)/2),$w,$h)
   foreach($i in $samples[$key]){
    if($i -ge $s.n){throw $key}
    $sx=($i%$s.cols)*$s.w
    $sy=[int][Math]::Floor($i/$s.cols)*$s.h
    $gfx.Clear([Drawing.Color]::Transparent)
    $gfx.DrawImage($bitmap,$dest,$sx,$sy,$s.w,$s.h,[Drawing.GraphicsUnit]::Pixel)
    $opaque=0
    for($y=0;$y -lt 16;$y++){for($x=0;$x -lt 16;$x++){
     $c=$tile.GetPixel($x,$y)
     $v=0
     if($c.A -ge 36){
      $v=192 -bor (($c.R -shr 6) -shl 4) -bor (($c.G -shr 6) -shl 2) -bor ($c.B -shr 6)
      $opaque++;$counts[$v]++
     }
     $colors.Add($v)
    }}
    Write-Output "$key $i $opaque pixels"
    if(!$opaque){throw "Empty frame $i"}
   }
  } finally { $gfx.Dispose();$tile.Dispose();$bitmap.Dispose();$stream.Dispose() }
  $pal=[int[]]::new(16)
  $used=1
  foreach($v in (192..255 | Sort-Object @{Expression={$counts[$_]};Descending=$true}, @{Expression={$_}})){
   if(!$counts[$v] -or $used -eq 16){break}
   $pal[$used++]=$v
  }
  $palettes.AddRange([byte[]]$pal)
  $lut=[byte[]]::new(256)
  foreach($v in 192..255){
   $best=100
   for($j=1;$j -lt $used;$j++){
    $error=0
    foreach($shift in 0,2,4){
     $d=(($v -shr $shift) -band 3)-(($pal[$j] -shr $shift) -band 3)
     $error+=$d*$d
    }
    if($error -lt $best){$best=$error;$lut[$v]=$j}
   }
  }
  for($i=0;$i -lt $colors.Count;$i+=2){
   $frames.Add(($lut[$colors[$i]] -shl 4) -bor $lut[$colors[$i+1]])
  }
 }
 if($palettes.Count -ne 112 -or $frames.Count -ne 4864){throw 'Unexpected pack size'}
 [IO.File]::WriteAllBytes("$PSScriptRoot/resources/legend-fx.bin",[byte[]]($palettes.ToArray()+$frames.ToArray()))
}finally{ $zip.Dispose() }
