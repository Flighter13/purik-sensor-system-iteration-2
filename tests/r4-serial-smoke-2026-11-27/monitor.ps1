$port = New-Object System.IO.Ports.SerialPort('COM3',115200,'None',8,'One')
$port.ReadTimeout = 1400
$port.DtrEnable = $true
$port.RtsEnable = $true
try {
 $port.Open()
 Start-Sleep -Milliseconds 1400
 1..6 | ForEach-Object {
  try { Write-Output $port.ReadLine() } catch { Write-Output 'READ_TIMEOUT' }
 }
} finally { if ($port.IsOpen) { $port.Close() } }
