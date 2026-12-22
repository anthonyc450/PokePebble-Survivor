# Render a 25-pixel launcher glyph and two matching store icons.
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$root = Split-Path $PSScriptRoot -Parent
$media = Join-Path $root 'media'
[void](New-Item -ItemType Directory -Force -Path $media)
$colors = @{}
foreach ($hex in '0B163B','12365B','19557C','082042','FFF8DA','EE3947','AB2041','FF7960','E3FAFF','86C4E3','FFFFFF','FFD754','52FFDA','000000') {
  $colors[$hex]=[Drawing.ColorTranslator]::FromHtml('#'+$hex)
}
foreach ($size in 25,80,144) {
  $small=$size -eq 25
  $icon=[Drawing.Bitmap]::new($size,$size)
  for ($y=0; $y -lt $size; $y++) {
    for ($x=0; $x -lt $size; $x++) {
      $grid=if ($small) {25} else {32}
      $a=[Math]::Floor(($x+0.5)*$grid/$size)-[Math]::Floor($grid/2)
      $b=[Math]::Floor(($y+0.5)*$grid/$size)-[Math]::Floor($grid/2)
      $r=$a*$a+$b*$b
      $c=if($b -gt 8){'0B163B'}elseif($b -gt -5){'12365B'}else{'19557C'}
      if(!$small -and ($r -le 156)){$c='FFF8DA'}
      if($r -le 133){
        $c='082042'
        if($r -lt 100 -and [Math]::Abs($b) -gt 1){
          if($b -lt 0){
            $c=if($a -gt 5){'AB2041'}elseif($b -lt -7){'FF7960'}else{'EE3947'}
            if(($a+5)*($a+5)+($b+5)*($b+5) -le 3){$c='FFFFFF'}
          }else{$c=if($r -gt 67 -or $a -gt 5){'86C4E3'}else{'E3FAFF'}}
        }
        if($r -le 22){$c='082042'}
        if($r -le 10){$c='FFFFFF'}
        if($r -le 3){$c='52FFDA'}
      }
      if(!$small){
        if(($a -eq 10 -and [Math]::Abs($b+10) -le 3) -or ($b -eq -10 -and [Math]::Abs($a-10) -le 2) -or ([Math]::Abs($b+10)+[Math]::Abs($a-10) -le 2)){$c='FFD754'}
        if(($a -eq -11 -and [Math]::Abs($b-9) -le 2) -or ($b -eq 9 -and [Math]::Abs($a+11) -le 1)){$c='52FFDA'}
      }else{
        $c=if($r -gt 133 -or $c -eq '082042' -or $r -le 3){'000000'}else{'FFFFFF'}
        if($b -lt -1 -and $r -gt 22 -and $r -lt 100 -and (($a+$b)%2 -eq 0)){$c='000000'}
      }
      $icon.SetPixel($x,$y,$colors[$c])
    }
  }
  $target=if($small){Join-Path $root 'resources/menu-icon.png'}else{Join-Path $media "icon-$size.png"}
  $icon.Save($target,[Drawing.Imaging.ImageFormat]::Png)
  $icon.Dispose()
}
