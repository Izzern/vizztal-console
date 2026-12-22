# ExtractIcons.ps1
# Saves the icon of each program in -Paths (separated by |) as a PNG file in
# -Out, named after the program's file, for example Spotify.exe.png.
# The Sound Deck shows these next to each app's slider.
#
# Programs whose icon can't be read (protected or Store apps, for example)
# get an empty "<name>.png.none" file instead, so they aren't tried again.
# Delete the Cache folder to read every icon again.

param(
    [Parameter(Mandatory = $true)][string]$Out,
    [Parameter(Mandatory = $true)][string]$Paths
)

Add-Type -AssemblyName System.Drawing
New-Item -ItemType Directory -Force -Path $Out | Out-Null

foreach ($path in ($Paths -split '\|')) {
    if ([string]::IsNullOrWhiteSpace($path)) { continue }
    $name = [System.IO.Path]::GetFileName($path)
    $png = Join-Path $Out ($name + '.png')
    if (Test-Path -LiteralPath $png) { continue }

    try {
        if (-not (Test-Path -LiteralPath $path)) { throw "Not found: $path" }
        $icon = [System.Drawing.Icon]::ExtractAssociatedIcon($path)
        if ($null -eq $icon) { throw "No icon: $path" }
        $bitmap = $icon.ToBitmap()
        $bitmap.Save($png, [System.Drawing.Imaging.ImageFormat]::Png)
        $bitmap.Dispose()
        $icon.Dispose()
    }
    catch {
        New-Item -ItemType File -Force -Path ($png + '.none') | Out-Null
    }
}
