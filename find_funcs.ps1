
$bytes = [System.IO.File]::ReadAllBytes('Content\InventorySystem\BA_PickUpItem.uasset')
$str = [System.Text.Encoding]::ASCII.GetString($bytes)

# Let's search for function names
$matches = [regex]::Matches($str, 'Function\x00[A-Za-z0-9_]+')
$matches | ForEach-Object { $_.Value } | Select-Object -Unique
