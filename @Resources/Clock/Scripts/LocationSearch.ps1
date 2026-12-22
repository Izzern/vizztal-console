Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12

# Your own settings file (not in git), where the chosen location is saved.
$weatherVarsPath = Join-Path $PSScriptRoot "..\Settings\VariablesWeather.user.inc"
$rainmeterExe = "$env:ProgramFiles\Rainmeter\Rainmeter.exe"
if (-not (Test-Path $rainmeterExe)) { $rainmeterExe = "${env:ProgramFiles(x86)}\Rainmeter\Rainmeter.exe" }

# Open-Meteo's free place search: no key needed. https://open-meteo.com/en/docs/geocoding-api
$searchUrl = "https://geocoding-api.open-meteo.com/v1/search?count=10&language=en&format=json&name="

$form = New-Object System.Windows.Forms.Form
$form.Text = "Search Location"
$form.Size = New-Object System.Drawing.Size(440, 345)
$form.StartPosition = "CenterScreen"
$form.FormBorderStyle = "FixedToolWindow"
$form.BackColor = [System.Drawing.Color]::FromArgb(30, 30, 36)
$form.ForeColor = [System.Drawing.Color]::White
$form.TopMost = $true
$form.KeyPreview = $true

$txtSearch = New-Object System.Windows.Forms.TextBox
$txtSearch.Location = New-Object System.Drawing.Point(12, 12)
$txtSearch.Size = New-Object System.Drawing.Size(400, 26)
$txtSearch.Font = New-Object System.Drawing.Font("Segoe UI", 10.5)
$txtSearch.BackColor = [System.Drawing.Color]::FromArgb(45, 45, 54)
$txtSearch.ForeColor = [System.Drawing.Color]::White
$txtSearch.BorderStyle = "FixedSingle"
$form.Controls.Add($txtSearch)

$txtStatus = New-Object System.Windows.Forms.TextBox
$txtStatus.Location = New-Object System.Drawing.Point(12, 42)
$txtStatus.Size = New-Object System.Drawing.Size(400, 34)
$txtStatus.Font = New-Object System.Drawing.Font("Segoe UI", 8.5)
$txtStatus.BackColor = [System.Drawing.Color]::FromArgb(30, 30, 36)
$txtStatus.ForeColor = [System.Drawing.Color]::FromArgb(180, 190, 205)
$txtStatus.BorderStyle = "None"
$txtStatus.Multiline = $true
$txtStatus.ReadOnly = $true
$txtStatus.ScrollBars = "Vertical"
$txtStatus.Text = 'Type a city, "city, state" or a postal code (e.g., Albany, NY or 12207)...'
$form.Controls.Add($txtStatus)

$listBox = New-Object System.Windows.Forms.ListBox
$listBox.Location = New-Object System.Drawing.Point(12, 82)
$listBox.Size = New-Object System.Drawing.Size(400, 175)
$listBox.Font = New-Object System.Drawing.Font("Segoe UI", 9.5)
$listBox.BackColor = [System.Drawing.Color]::FromArgb(40, 40, 48)
$listBox.ForeColor = [System.Drawing.Color]::White
$listBox.BorderStyle = "FixedSingle"
$form.Controls.Add($listBox)

$btnApply = New-Object System.Windows.Forms.Button
$btnApply.Location = New-Object System.Drawing.Point(312, 265)
$btnApply.Size = New-Object System.Drawing.Size(100, 28)
$btnApply.Text = "Select"
$btnApply.FlatStyle = "Flat"
$btnApply.BackColor = [System.Drawing.Color]::FromArgb(0, 120, 215)
$btnApply.ForeColor = [System.Drawing.Color]::White
$form.Controls.Add($btnApply)

$script:currentResults = @()
$timer = New-Object System.Windows.Forms.Timer
$timer.Interval = 400

$timer.Add_Tick({
    $timer.Stop()
    $raw = $txtSearch.Text.Trim()
    if ($raw.Length -lt 2) {
        $listBox.Items.Clear()
        $txtStatus.Text = "Type at least 2 characters..."
        return
    }
    $txtStatus.Text = "Searching..."
    $form.Refresh()

    try {
        $items = @()
        $parsed = Invoke-RestMethod -Uri ($searchUrl + [uri]::EscapeDataString($raw)) -TimeoutSec 8
        foreach ($place in @($parsed.results)) {
            if ($null -eq $place -or $null -eq $place.latitude -or $null -eq $place.longitude) { continue }
            # "Albany, New York" for places in a state or region, "London, United Kingdom" otherwise.
            $region = if ($place.admin1) { $place.admin1 } else { $place.country }
            $name = if ($region) { "$($place.name), $region" } else { $place.name }
            $label = if ($place.country_code) { "$name ($($place.country_code))" } else { $name }
            $items += [PSCustomObject]@{
                Name    = $name
                Address = $label
                Lat     = [math]::Round([double]$place.latitude, 4)
                Lon     = [math]::Round([double]$place.longitude, 4)
            }
        }

        $script:currentResults = @($items)
        $listBox.Items.Clear()
        foreach ($loc in $script:currentResults) {
            $listBox.Items.Add("$($loc.Address)  [$($loc.Lat), $($loc.Lon)]") | Out-Null
        }

        if ($script:currentResults.Count -gt 0) {
            $listBox.SelectedIndex = 0
            $txtStatus.Text = "Double-click a location or click Select ($($script:currentResults.Count) found):"
        } else {
            $txtStatus.Text = "No matching locations found."
        }
    } catch {
        $errDetail = $_.Exception.Message
        if ($_.Exception.InnerException) { $errDetail += " | Inner: " + $_.Exception.InnerException.Message }
        $txtStatus.Text = "Error: $errDetail"
    }
})

$txtSearch.Add_TextChanged({
    $timer.Stop()
    $timer.Start()
})

$applySelection = {
    $idx = $listBox.SelectedIndex
    if ($idx -ge 0 -and $idx -lt $script:currentResults.Count) {
        $chosen = $script:currentResults.GetValue($idx)
        $content = if (Test-Path $weatherVarsPath) { Get-Content -Path $weatherVarsPath -Raw } else { "[Variables]`r`n" }
        if (-not $content) { $content = "[Variables]`r`n" }
        $content = $content -replace '(?m)^\s*(Latitude|Longitude|LocationName)=.*\r?\n?', ''
        $content = $content.TrimEnd() + "`r`nLatitude=$($chosen.Lat)`r`nLongitude=$($chosen.Lon)`r`nLocationName=$($chosen.Name)`r`n"
        # UTF-16, so place names such as Zürich or São Paulo reach Rainmeter intact.
        Set-Content -Path $weatherVarsPath -Value $content -NoNewline -Encoding Unicode
        if (Test-Path $rainmeterExe) {
            Start-Process -FilePath $rainmeterExe -ArgumentList "!RefreshAll" -WindowStyle Hidden
        }
        $form.Close()
    }
}

$form.Add_KeyDown({
    if ($_.KeyCode -eq "Escape") { $form.Close() }
})

$btnApply.Add_Click($applySelection)
$listBox.Add_DoubleClick($applySelection)
$form.AcceptButton = $btnApply
$form.Add_Shown({ $txtSearch.Focus() })

[void]$form.ShowDialog()
