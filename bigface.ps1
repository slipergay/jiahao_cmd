Add-Type -AssemblyName System.Windows.Forms

$form = New-Object System.Windows.Forms.Form
$form.Text = "Jiahao never die!!!"
$form.Size = New-Object System.Drawing.Size(900, 900)
$form.StartPosition = "CenterScreen"

$label = New-Object System.Windows.Forms.Label
$label.Text = "Jiahao never die!!!"
$label.Font = New-Object System.Drawing.Font("微软雅黑", 100, [System.Drawing.FontStyle]::Bold)
$label.ForeColor = "Red"
$label.AutoSize = $true
$label.Location = New-Object System.Drawing.Point(60, 140)

$form.Controls.Add($label)
$form.TopMost = $true
$form.ShowDialog()