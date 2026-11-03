param(
    [switch]$Todos
)

$ErrorActionPreference = 'Stop'

$raiz = Split-Path -Parent $PSScriptRoot
$bin = Join-Path $raiz 'bin'
$executavel = Join-Path $bin 'eventos.exe'

$locais = @()
if ($env:MSYS2_LOCATION) {
    $locais += (Join-Path $env:MSYS2_LOCATION 'ucrt64\bin\gcc.exe')
}
$locais += 'C:\msys64\ucrt64\bin\gcc.exe'

$comando = Get-Command 'gcc.exe' -ErrorAction SilentlyContinue
if ($comando) {
    $locais += $comando.Source
}

$gcc = $locais | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } |
    Select-Object -First 1

if (-not $gcc) {
    throw 'GCC nao encontrado. Instale o GCC do MSYS2 UCRT64.'
}

$env:PATH = (Split-Path -Parent $gcc) + ';' + $env:PATH

if (-not (Test-Path -LiteralPath $bin)) {
    New-Item -ItemType Directory -Path $bin | Out-Null
}

$fontes = @(Get-ChildItem -LiteralPath (Join-Path $raiz 'src') -Filter '*.c' -File |
    Sort-Object Name | ForEach-Object { $_.FullName })

if ($fontes.Count -eq 0) {
    throw 'Nenhum arquivo C encontrado.'
}

Write-Host 'Compilando para Windows...'
& $gcc '-std=c11' '-Wall' '-Wextra' '-Wpedantic' '-O2' @fontes '-o' $executavel
if ($LASTEXITCODE -ne 0) {
    throw 'Falha na compilacao.'
}

$testes = @('t01', 't06', 't07', 't08')
if ($Todos) {
    $testes = @('t01', 't02', 't03', 't04', 't05', 't06', 't07', 't08')
}

foreach ($teste in $testes) {
    $entrada = Join-Path $raiz "testes\$teste.in"
    $esperado = Join-Path $raiz "testes\$teste.out"
    $gerado = Join-Path $bin "$teste.resultado.out"

    # Arquivos .in devem entrar sem alterar quebras de linha.
    $processo = Start-Process -FilePath $executavel -NoNewWindow -Wait -PassThru `
        -RedirectStandardInput $entrada -RedirectStandardOutput $gerado

    if ($processo.ExitCode -ne 0) {
        throw "$teste falhou ao executar."
    }

    $linhasEsperadas = [System.IO.File]::ReadAllLines($esperado)
    $linhasGeradas = [System.IO.File]::ReadAllLines($gerado)

    if ($linhasEsperadas.Length -ne $linhasGeradas.Length) {
        throw "${teste}: quantidade de linhas diferente. Veja $gerado"
    }

    for ($i = 0; $i -lt $linhasEsperadas.Length; $i++) {
        if ($linhasEsperadas[$i].TrimEnd() -cne $linhasGeradas[$i].TrimEnd()) {
            $linha = $i + 1
            throw "${teste}: diferenca na linha $linha. Veja $gerado"
        }
    }

    Write-Host "$teste passou."
}

$fontesTad = @('abb.c', 'atividade.c', 'lista.c', 'fila.c') |
    ForEach-Object { Join-Path $raiz "src\\$_" }
$fonteTeste = Join-Path $raiz 'testes\test_abb_stress.c'
$execTeste = Join-Path $bin 'test_abb_stress.exe'

& $gcc '-std=c11' '-Wall' '-Wextra' '-Wpedantic' '-O2' @fontesTad $fonteTeste '-o' $execTeste
if ($LASTEXITCODE -ne 0) {
    throw 'Falha na compilacao do teste de estresse.'
}

& $execTeste
if ($LASTEXITCODE -ne 0) {
    throw 'Teste de estresse da ABB falhou.'
}

Write-Host "Pronto: $executavel"
