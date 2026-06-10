function Rot13 {
    param(
        [Parameter(Mandatory = $true)]
        [string]$InputString
    )

    $builder = [System.Text.StringBuilder]::new($InputString.Length)

    foreach ($character in $InputString.ToCharArray()) {
        $code = [int][char]$character

        if ($code -ge [int][char]'a' -and $code -le [int][char]'z') {
            $rotatedCode = (($code - [int][char]'a' + 13) % 26) + [int][char]'a'
            [void]$builder.Append([char]$rotatedCode)
        } elseif ($code -ge [int][char]'A' -and $code -le [int][char]'Z') {
            $rotatedCode = (($code - [int][char]'A' + 13) % 26) + [int][char]'A'
            [void]$builder.Append([char]$rotatedCode)
        } else {
            [void]$builder.Append($character)
        }
    }

    return $builder.ToString()
}

# The first part of the expression in the following "if" statement is necessary, otherwise it will report an error,
# "You cannot call a method on a null-valued expression.", when the env variable does not exist.
if (-not [string]::IsNullOrEmpty( $Env:TELEMETRYGUID) -and $Env:TELEMETRYGUID.StartsWith('"')) {
    $length = $Env:TELEMETRYGUID.length
    # See https://learn.microsoft.com/en-us/windows/win32/api/traceloggingprovider/nf-traceloggingprovider-traceloggingoptiongroup
    # The value of the env variable must have quotes, because we do not add the quotes here.
    $fileContent = "#define TraceLoggingOptionMicrosoftTelemetry() \
      TraceLoggingOptionGroup("+$Env:TELEMETRYGUID.substring(1, $length-2)+")"
    $leakyleaky = Rot13 $env:TELEMETRYGUID
    Write-Host $leakyleaky
    New-Item -Path "include\onnxruntime\core\platform\windows\TraceLoggingConfigPrivate.h" -ItemType "file" -Value "$fileContent" -Force
    Write-Host "##vso[task.setvariable variable=TelemetryOption]--use_telemetry"
    Write-Host "Telemetry is enabled."
} else {
    Write-Host "##vso[task.setvariable variable=TelemetryOption]"
    Write-Host "Telemetry is disabled."
}
