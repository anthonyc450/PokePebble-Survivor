# Compile the supplied 6 by 4 texture atlas to native Pebble color samples.
# The original atlas is read only. Each record is width, height and ARGB8 pixels.
param([Parameter(Mandatory=$true)][string]$Sheet)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$atlas=[System.Drawing.Bitmap]::new((Resolve-Path -LiteralPath $Sheet).Path)
$bytes=[System.Collections.Generic.List[byte]]::new()
try {
    if ($atlas.Width -ne 1200 -or $atlas.Height -ne 943) {throw 'Expected the 1200 by 943 starter atlas'}
    $widths=20,21,21,15,20,18,21,13,19,18,19,13,20,18,16,17,17,18,17,25,17,19,18,22
    $heights=19,19,17,19,18,18,21,19,18,22,22,19,17,18,18,22,19,19,18,21,20,23,28,25
    for ($i=0;$i -lt 24;$i++) {
        $w=$widths[$i];$h=$heights[$i]
        $cx=100+200*($i%6);$cy=171.5+200*[Math]::Floor($i/6)
        $step=if($i -eq 22){7.0}else{7.21}
        $pixels=[byte[]]::new($w*$h)
        $outside=[System.Collections.Generic.Queue[int]]::new()
        for ($y=0;$y -lt $h;$y++) {
            for ($x=0;$x -lt $w;$x++) {
                $u=[Math]::Floor($cx+($x+0.5-$w/2)*$step)
                $v=[Math]::Floor($cy+($y+0.5-$h/2)*$step)
                $c=$atlas.GetPixel($u,$v)
                $p=$y*$w+$x
                $pixels[$p]=192+16*($c.R -shr 6)+4*($c.G -shr 6)+($c.B -shr 6)
                if($c.R -gt 235 -and $c.G -gt 235 -and $c.B -gt 235) {
                    $pixels[$p]=1
                    if(!$x -or !$y -or $x -eq $w-1 -or $y -eq $h-1){$outside.Enqueue($p)}
                }
            }
        }
        # Only the white background around the sprite is transparent. Keep eyes and highlights.
        while ($outside.Count) {
            $p=$outside.Dequeue()
            if($pixels[$p] -ne 1){continue}
            $pixels[$p]=0
            foreach($d in @(-1,1,(-$w),$w)){
                $q=$p+$d
                if($q -ge 0 -and $q -lt $pixels.Length -and [Math]::Abs(($q%$w)-($p%$w)) -le 1 -and $pixels[$q] -eq 1){$outside.Enqueue($q)}
            }
        }
        $bytes.Add($w);$bytes.Add($h)
        foreach ($pixel in $pixels){if($pixel -eq 1){$bytes.Add(255)}else{$bytes.Add($pixel)}}
    }
    [IO.File]::WriteAllBytes((Join-Path $PSScriptRoot resources/starters.dat),$bytes.ToArray())
} finally {$atlas.Dispose()}
