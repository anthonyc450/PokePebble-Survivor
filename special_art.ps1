param([Parameter(Mandatory)][string]$Archive)
# Convert the supplied PokéTide moves12 icon sheets and frame data to Pebble ARGB8.
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
Add-Type -AssemblyName System.Drawing
$zip=[IO.Compression.ZipFile]::OpenRead((Resolve-Path $Archive))
function Read-MoveEntry([string]$path) {
 $reader=[IO.StreamReader]::new($zip.GetEntry("poketide-main/$path").Open())
 try { $reader.ReadToEnd() } finally { $reader.Dispose() }
}
function Get-WatchColor([Drawing.Color]$c) {
 if($c.A -lt 90){return 0}
 return 192 -bor (($c.R -shr 6) -shl 4) -bor (($c.G -shr 6) -shl 2) -bor ($c.B -shr 6)
}
$data=[Collections.Generic.List[byte]]::new()
function Add-MoveFrame([int]$width,[int]$height,[byte[]]$pixels) {
 if($pixels.Length -ne $width*$height -or $pixels.Length -gt 256 -or !($pixels -gt 0)){throw 'Bad animation frame'}
 $data.Add($width)
 $data.Add($height)
 $data.AddRange($pixels)
 $data.AddRange([byte[]]::new(256-$pixels.Length))
}
try {
 $spec=Read-MoveEntry 'assets/moves12/contract.json' | ConvertFrom-Json
 $shapes=(Read-MoveEntry 'assets/moves12/fx-shapes.json' | ConvertFrom-Json).fx
 $vfx=Read-MoveEntry 'js/entities/vfx.js'
 $provenance=(Read-MoveEntry 'assets/moves12/provenance.json' | ConvertFrom-Json).files
 $order='venoshock metal-burst avalanche phantom-force tailwind electroweb knock-off attack-order rollout circle-throw charm scale-shot'
 if(($spec.icons.id -join ' ') -ne $order){throw 'Unexpected moves12 order'}
 foreach($entry in $provenance){
  $stream=$zip.GetEntry("poketide-main/assets/moves12/"+$entry.file).Open()
  try { if((Get-FileHash -InputStream $stream).Hash -ne $entry.sha256){throw $entry.file} }
  finally { $stream.Dispose() }
 }
 foreach($move in $spec.icons){
  $s=$zip.GetEntry("poketide-main/assets/moves12/icon-$($move.id).png").Open()
  $bmp=[Drawing.Bitmap]::new($s)
  try {
   if($bmp.Width -ne 32 -or $bmp.Height -ne 32){throw $move.id}
   $pixels=for($y=0;$y -lt 32;$y+=2){for($x=0;$x -lt 32;$x+=2){
    Get-WatchColor $bmp.GetPixel($x+1,$y+1)
   }}
   Add-MoveFrame 16 16 $pixels
  }finally{ $bmp.Dispose();$s.Dispose() }
 }
 $start=@()
 $counts=@()
 foreach($entry in $spec.fx){
  $file=$entry.file
  $shape=$shapes.$file
  $move=$spec.icons | Where-Object {$file.StartsWith("fx-$($_.id)-")}
  $type=$move.type
  $colors=[regex]::Match($vfx,"(?m)^\s*"+$type+":\s*\[([^\]]+)\]").Groups[1].Value
  $palette=@(0)+@([regex]::Matches($colors,'#[0-9a-fA-F]{6}') | ForEach-Object {
   Get-WatchColor ([Drawing.ColorTranslator]::FromHtml($_.Value))
  })
  if($palette.Count -ne 6 -or $shape.frames.Count -ne $entry.frames){throw $file}
  $start+=$data.Count/258
  $counts+=$entry.frames
  $s=$zip.GetEntry("poketide-main/assets/moves12/$file").Open()
  $bmp=[Drawing.Bitmap]::new($s)
  try {
   $w,$h=$entry.frame
   if($bmp.Width -ne $w*$entry.frames -or $bmp.Height -ne $h){throw $file}
   for($f=0;$f -lt $entry.frames;$f++){
    $pixels=for($y=0;$y -lt $h;$y++){for($x=0;$x -lt $w;$x++){
     $index='.odmlw'.IndexOf($shape.frames[$f][$y][$x])
     $color=$bmp.GetPixel($x+$f*$w,$y)
     if($index -lt 0 -or (($index -eq 0) -ne ($color.A -eq 0))){throw "Frame mismatch $file"}
     if($index -and [Drawing.ColorTranslator]::ToHtml($color) -ne $spec.fx_palette[$index-1] -and
        $color.ToArgb() -ne [Drawing.ColorTranslator]::FromHtml($spec.fx_palette[$index-1]).ToArgb()){throw "Shade mismatch $file"}
     $palette[$index]
    }}
    Add-MoveFrame $w $h $pixels
   }
  } finally { $bmp.Dispose();$s.Dispose() }
 }
 if($data.Count -ne 45*258){throw 'Incomplete pack'}
 [IO.File]::WriteAllBytes((Join-Path $PSScriptRoot 'resources/specials.bin'),$data.ToArray())
 "Verified $($spec.icons.Count) icons and $($data.Count/258-12) frames from $($counts.Count) sheets"
 "Starts $($start -join ',')"
 "Counts $($counts -join ',')"
} finally { $zip.Dispose() }
