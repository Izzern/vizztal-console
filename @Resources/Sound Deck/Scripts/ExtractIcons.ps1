# ExtractIcons.ps1
# Saves the icon of each program in -Paths (separated by |) as a PNG file in
# -Out, named after the program's file, for example Spotify.exe.png.
# The Sound Deck shows these next to each app's slider.
#
# Microsoft Store apps (Windows 11's Media Player, for example) often have no
# icon inside their program file, only a blank window picture. Their logo is
# a PNG file listed in the app's AppxManifest.xml, so that is copied instead
# and saved as <name>.store.png.
#
# Programs whose icon can't be read get an empty "<name>.png.none" file
# instead (.store.png.none for Store apps), so they aren't tried again.
# Delete the Cache folder to read every icon again.

param(
    [Parameter(Mandatory = $true)][string]$Out,
    [Parameter(Mandatory = $true)][string]$Paths
)

Add-Type -AssemblyName System.Drawing
New-Item -ItemType Directory -Force -Path $Out | Out-Null

# Finds the best logo file of the Store app that $ExePath belongs to, or
# returns nothing when there is none.
function Get-StoreLogo([string]$ExePath) {
    # The app's folder is the closest one above the program with a manifest.
    $root = [System.IO.Path]::GetDirectoryName($ExePath)
    while ($root -and -not (Test-Path -LiteralPath (Join-Path $root 'AppxManifest.xml'))) {
        $root = [System.IO.Path]::GetDirectoryName($root)
    }
    if (-not $root) { return }

    $manifest = New-Object System.Xml.XmlDocument
    $manifest.Load((Join-Path $root 'AppxManifest.xml'))

    # A package can hold several apps: use the one that starts this program,
    # or the first one.
    $apps = @($manifest.SelectNodes("//*[local-name()='Application']"))
    $exe = [System.IO.Path]::GetFileName($ExePath)
    $app = $apps | Where-Object { ($_.GetAttribute('Executable') -split '[\\/]')[-1] -eq $exe } | Select-Object -First 1
    if (-not $app) { $app = $apps | Select-Object -First 1 }

    $logos = @()
    if ($app) {
        $visual = $app.SelectSingleNode("*[local-name()='VisualElements']")
        if ($visual) { $logos += $visual.GetAttribute('Square44x44Logo'), $visual.GetAttribute('Square150x150Logo') }
    }
    $storeLogo = $manifest.SelectSingleNode("/*/*[local-name()='Properties']/*[local-name()='Logo']")
    if ($storeLogo) { $logos += $storeLogo.InnerText }

    foreach ($logo in $logos) {
        if (-not $logo) { continue }
        # The manifest says Assets\Logo.png, but the files are usually
        # Logo.scale-200.png, Logo.targetsize-48_altform-unplated.png and so on.
        $full = Join-Path $root $logo
        $folder = [System.IO.Path]::GetDirectoryName($full)
        $base = [System.IO.Path]::GetFileNameWithoutExtension($full)
        if (-not (Test-Path -LiteralPath $folder)) { continue }
        $pattern = '^' + [regex]::Escape($base) + '(\.[^.]+)?\.png$'

        $best = Get-ChildItem -LiteralPath $folder -File |
            Where-Object { $_.Name -match $pattern -and $_.Name -notmatch 'contrast-|lightunplated' } |
            Sort-Object -Descending -Property @{ Expression = {
                # "targetsize" logos have the least empty space around them and
                # "unplated" ones have no colored square behind them. 48 pixels
                # covers the largest Sound Deck size.
                $score = 0
                if ($_.Name -match 'targetsize-(\d+)') {
                    $size = [int]$Matches[1]
                    $score = if ($size -ge 48) { 3000 - $size } else { 1000 + $size }
                }
                elseif ($_.Name -match 'scale-(\d+)') { $score = [int]$Matches[1] }
                if ($_.Name -match 'altform-unplated') { $score += 500 }
                $score
            } } | Select-Object -First 1
        if ($best) { return $best.FullName }
    }
}

foreach ($path in ($Paths -split '\|')) {
    if ([string]::IsNullOrWhiteSpace($path)) { continue }
    $name = [System.IO.Path]::GetFileName($path)
    $isStore = $path -like '*\WindowsApps\*'
    # SoundDeck.lua looks for the same names.
    $png = Join-Path $Out ($name + $(if ($isStore) { '.store.png' } else { '.png' }))
    if (Test-Path -LiteralPath $png) { continue }

    if ($isStore) {
        try {
            $logo = Get-StoreLogo $path
            if ($logo) {
                [System.IO.File]::WriteAllBytes($png, [System.IO.File]::ReadAllBytes($logo))
                continue
            }
        }
        catch { }
        # No logo found: try the program file like any other app.
    }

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
