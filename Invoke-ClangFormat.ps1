<#
.SYNOPSIS
    This script recursively scans formats C source files using clang-format.
.DESCRIPTION
    The script uses clang-format to format all C source files in the current directory and
    its subdirectories, excluding specified folders.
    It modifies the files in-place and uses the .clang-format configuration file if present.
.EXAMPLE
    .\Invoke-ClangFormat.ps1
#>

# 1. Define the target extensions and the folders you want to exclude
$extensions = @("*.c", "*.h")
$excludedFolders = @("Debug", "Shared", ".cache", ".git", "bin", "obj", "docs", "build")

Write-Host "Scanning for source files in: $pwd" -ForegroundColor Cyan

# 2. Convert the exclusion array into a clean regex pattern
# E.g., "\\(Debug|Shared)\\" matches \Debug\ or \Shared\ anywhere in the file path
$excludeRegex = "\\(" + ($excludedFolders -join '|') + ")\\"

# 3. Retrieve all .c and .h files recursively
$targetFiles = Get-ChildItem -Path . -Include $extensions -File -Recurse | 
    Where-Object { $_.FullName -notmatch $excludeRegex }

# 4. Format the files in-place
if ($null -eq $targetFiles -or $targetFiles.Count -eq 0) {
    Write-Host "No matching source files found." -ForegroundColor Yellow
} else {
    Write-Host "Found $($targetFiles.Count) files. Executing clang-format..." -ForegroundColor Yellow
    
    foreach ($file in $targetFiles) {
        Write-Host " -> Formatting: $($file.FullName)"
        
        # -i: Modifies the file in-place
        # --style=file: Forces it to search upward for .clang-format file
        clang-format -i --style=file $file.FullName
    }
    
    Write-Host "`nAll source files have been formatted successfully!" -ForegroundColor Green
}
