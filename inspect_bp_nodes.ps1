
$bytes = [System.IO.File]::ReadAllBytes('Content\InventorySystem\BA_PickUpItem.uasset')
$str = [System.Text.Encoding]::ASCII.GetString($bytes)

# Search for calls to FindFragmentByClass and SetStaticMesh
$nodes = [regex]::Matches($str, '([A-Za-z0-9_]+K2Node[A-Za-z0-9_]+|K2Node_[A-Za-z0-9_]+)')
Write-Output "Nodes found:"
$nodes | ForEach-Object { $_.Value } | Select-Object -Unique

# Let's inspect where SetStaticMesh is referenced in the graph
$idx = 0
while (($idx = $str.IndexOf("SetStaticMesh", $idx)) -ge 0) {
    Write-Output "--- At $idx ---"
    $start = [Math]::Max(0, $idx - 150)
    $len = [Math]::Min(300, $str.Length - $start)
    $slice = $str.Substring($start, $len)
    $clean = -join ($slice.ToCharArray() | ForEach-Object { if ([char]::IsLetterOrDigit($_) -or $_ -eq '_' -or $_ -eq ' ' -or $_ -eq '.') { $_ } else { ' ' } })
    Write-Output $clean
    $idx += 13
}
