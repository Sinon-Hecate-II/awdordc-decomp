
cd "C:\Users\Techo\Downloads\awdordc-decomp"

# 1. Enter your ByteMatch upload token
$token = Read-Host "Enter your ByteMatch upload token"

# 2. Get the current GitHub commit
$commit = (git rev-parse HEAD).Trim()

# 3. Check the compressed report exists
if (-not (Test-Path "build\yw2e\report.json.gz")) {
    throw "Compressed report not found. Run the compression script first."
}

# 4. Upload the compressed report to ByteMatch
curl.exe --fail-with-body -X POST `
  -H "Authorization: Bearer $token" `
  -H "Content-Type: application/json" `
  -H "Content-Encoding: gzip" `
  --data-binary "@build/yw2e/report.json.gz" `
  "https://bytematch.dev/api/v1/projects/Sinon-Hecate-II/awdordc-decomp/reports?version=yw2e&commit=$commit"
