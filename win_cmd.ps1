# SPDX-License-Identifier: Apache-2.0
#
# Copyright (C) 2023-2024 ArtInChip Technology Co., Ltd

if ((Get-Location).Path -eq "C:\Windows\system32") {
    Write-Host "Current user is administrator, need change path to Luban-Lite..."
    Set-Location $PSScriptRoot
}

$env:PYTHONIOENCODING = "UTF-8"
$env:SDK_PRJ_TOP_DIR = $PWD.ProviderPath
$env:PATH = "$env:SDK_PRJ_TOP_DIR\tools\env\tools\bin;$env:PATH"
$env:PATH = "$env:SDK_PRJ_TOP_DIR\tools\env\tools\Python27\Scripts;$env:PATH"
$env:PATH = "$env:SDK_PRJ_TOP_DIR\tools\env\tools\Python38;$env:PATH"
$env:PATH = "$env:SDK_PRJ_TOP_DIR\tools\scripts\onestep;$env:PATH"

$env:ENV_ROOT = "$env:SDK_PRJ_TOP_DIR\tools\env"
$env:PKGS_ROOT = "$env:ENV_ROOT\packages"
$env:RTT_ROOT = "$env:SDK_PRJ_TOP_DIR\kernel\rt-thread"

# Define functions for OneStep commands
function list {
    scons --list-noboot -C $env:SDK_PRJ_TOP_DIR
}

function bm {
    boot_menuconfig
}

function km {
    app_menuconfig
}

function m {
    make_boot_and_app
}

function mb {
    make_boot_and_app
}

function mu {
    make_boot
}

function ms {
    make_boot
}

function ma {
    make_app
}

function c {
    clean_boot_and_app
}

function mc {
    make_boot_and_app clean
}

function i {
    scons --info -C $env:SDK_PRJ_TOP_DIR
}

function aicupg {
    scons --aicupg -C $env:SDK_PRJ_TOP_DIR
}

function croot {
    Set-Location $env:SDK_PRJ_TOP_DIR
}

function cr {
    Set-Location $env:SDK_PRJ_TOP_DIR
}

function cb {
    cbuild
}

function co {
    cout
}

function ct {
    ctarget
}

function update {
    sdk_update
}

# Set UTF-8 encoding
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
[Console]::InputEncoding = [System.Text.Encoding]::UTF8
$OutputEncoding = [System.Text.Encoding]::UTF8

# Display welcome message
Write-Host @"
Luban-Lite command for Windows

     _         _   ___        ___ _     _
    / \   _ __| |_|_ _|_ __  / __| |__ (_)_ __
   / _ \ | '__| __| | | '_ \| |  | '_ \| | '_ \
  / ___ \| |  | |_| | | | | | |__| | | | | |_) |
 /_/   \_\_|   \__|___|_| |_|\___|_| |_|_| .__/
                                         |_|    
"@