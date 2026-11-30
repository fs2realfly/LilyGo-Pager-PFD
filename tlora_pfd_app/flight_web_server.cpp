/**
 * @file flight_web_server.cpp
 * @brief Embedded Web Server implementation for Flight Log access, download, and deletion
 */

#include "flight_web_server.h"
#include <FS.h>
#include <SD.h>
#include "bus_lock.h"
#include <LilyGoLib.h>

FlightWebServer g_web_server;

// ==========================================
// Embedded Responsive Glass-Cockpit Web UI
// ==========================================
static const char PAGE_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Flight Data Recorder - LilyGo T-LoRa Pager</title>
<style>
:root {
  --bg-dark: #0a0e14;
  --bg-card: #131a24;
  --bg-card-hover: #192230;
  --border: #233042;
  --accent-cyan: #00d2ff;
  --accent-green: #00e676;
  --accent-amber: #ffaa00;
  --accent-red: #ff4757;
  --text-main: #f0f4f8;
  --text-dim: #8b9bb4;
  --font: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
}
* { box-sizing: border-box; margin: 0; padding: 0; }
body {
  background-color: var(--bg-dark);
  color: var(--text-main);
  font-family: var(--font);
  min-height: 100vh;
  padding: 1.25rem;
}
.container {
  max-width: 960px;
  margin: 0 auto;
}
header {
  display: flex;
  flex-wrap: wrap;
  justify-content: space-between;
  align-items: center;
  gap: 1rem;
  padding-bottom: 1.25rem;
  border-bottom: 1px solid var(--border);
  margin-bottom: 1.5rem;
}
.brand {
  display: flex;
  align-items: center;
  gap: 0.75rem;
}
.brand-icon {
  width: 44px;
  height: 44px;
  background: linear-gradient(135deg, #00d2ff 0%, #0072ff 100%);
  border-radius: 10px;
  display: flex;
  align-items: center;
  justify-content: center;
  font-size: 1.5rem;
  box-shadow: 0 4px 15px rgba(0, 210, 255, 0.3);
}
.brand-text h1 {
  font-size: 1.35rem;
  font-weight: 700;
  letter-spacing: -0.02em;
}
.brand-text p {
  font-size: 0.85rem;
  color: var(--text-dim);
}
.stats-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(180px, 1fr));
  gap: 0.75rem;
  margin-bottom: 1.5rem;
}
.stat-card {
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-radius: 10px;
  padding: 0.85rem 1rem;
  display: flex;
  flex-direction: column;
  gap: 0.25rem;
}
.stat-label {
  font-size: 0.75rem;
  text-transform: uppercase;
  letter-spacing: 0.05em;
  color: var(--text-dim);
}
.stat-value {
  font-size: 1.15rem;
  font-weight: 700;
  display: flex;
  align-items: center;
  gap: 0.4rem;
}
.toolbar {
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-radius: 12px;
  padding: 0.85rem 1.25rem;
  display: flex;
  flex-wrap: wrap;
  justify-content: space-between;
  align-items: center;
  gap: 0.75rem;
  margin-bottom: 1.25rem;
}
.toolbar-actions {
  display: flex;
  flex-wrap: wrap;
  gap: 0.5rem;
  align-items: center;
}
.btn {
  background: var(--border);
  color: var(--text-main);
  border: none;
  border-radius: 8px;
  padding: 0.5rem 0.9rem;
  font-size: 0.85rem;
  font-weight: 600;
  cursor: pointer;
  display: inline-flex;
  align-items: center;
  gap: 0.4rem;
  transition: all 0.2s ease;
  text-decoration: none;
}
.btn:hover:not(:disabled) {
  transform: translateY(-1px);
  filter: brightness(1.15);
}
.btn:disabled {
  opacity: 0.45;
  cursor: not-allowed;
}
.btn-primary { background: linear-gradient(135deg, #00d2ff 0%, #0072ff 100%); color: #fff; }
.btn-danger { background: linear-gradient(135deg, #ff4757 0%, #c0392b 100%); color: #fff; }
.btn-success { background: linear-gradient(135deg, #00e676 0%, #00b894 100%); color: #111; }
.btn-secondary { background: #233042; color: #fff; }
.search-box {
  background: var(--bg-dark);
  border: 1px solid var(--border);
  border-radius: 8px;
  padding: 0.5rem 0.75rem;
  color: #fff;
  font-size: 0.85rem;
  outline: none;
  min-width: 180px;
}
.search-box:focus { border-color: var(--accent-cyan); }
.table-card {
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-radius: 12px;
  overflow: hidden;
  box-shadow: 0 8px 30px rgba(0,0,0,0.4);
}
table {
  width: 100%;
  border-collapse: collapse;
  text-align: left;
  font-size: 0.9rem;
}
th {
  background: #101620;
  padding: 0.9rem 1rem;
  font-size: 0.8rem;
  text-transform: uppercase;
  letter-spacing: 0.05em;
  color: var(--text-dim);
  border-bottom: 1px solid var(--border);
}
td {
  padding: 0.85rem 1rem;
  border-bottom: 1px solid rgba(35, 48, 66, 0.6);
  vertical-align: middle;
}
tr:hover td {
  background: var(--bg-card-hover);
}
.badge {
  display: inline-block;
  padding: 0.2rem 0.5rem;
  border-radius: 6px;
  font-size: 0.72rem;
  font-weight: 700;
  letter-spacing: 0.04em;
}
.badge-csv { background: rgba(0, 230, 118, 0.15); color: #00e676; border: 1px solid rgba(0, 230, 118, 0.4); }
.badge-kml { background: rgba(0, 210, 255, 0.15); color: #00d2ff; border: 1px solid rgba(0, 210, 255, 0.4); }
.file-name {
  font-weight: 600;
  display: flex;
  align-items: center;
  gap: 0.5rem;
}
.actions-cell {
  display: flex;
  gap: 0.4rem;
  justify-content: flex-end;
}
.empty-state {
  padding: 3rem 1rem;
  text-align: center;
  color: var(--text-dim);
}
.empty-icon { font-size: 2.5rem; margin-bottom: 0.5rem; }
.modal-overlay {
  position: fixed;
  top: 0; left: 0; right: 0; bottom: 0;
  background: rgba(0, 0, 0, 0.75);
  display: flex;
  align-items: center;
  justify-content: center;
  z-index: 1000;
  opacity: 0;
  pointer-events: none;
  transition: opacity 0.2s ease;
  backdrop-filter: blur(4px);
}
.modal-overlay.active { opacity: 1; pointer-events: auto; }
.modal {
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-radius: 14px;
  padding: 1.5rem;
  width: 90%;
  max-width: 440px;
  box-shadow: 0 20px 40px rgba(0,0,0,0.6);
}
.modal h3 { font-size: 1.15rem; margin-bottom: 0.5rem; color: #ff4757; }
.modal p { color: var(--text-dim); font-size: 0.9rem; margin-bottom: 1.25rem; line-height: 1.4; }
.modal-actions { display: flex; justify-content: flex-end; gap: 0.75rem; }
.toast {
  position: fixed;
  bottom: 1.5rem;
  right: 1.5rem;
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-left: 4px solid var(--accent-cyan);
  padding: 0.8rem 1.2rem;
  border-radius: 8px;
  box-shadow: 0 8px 25px rgba(0,0,0,0.5);
  font-size: 0.85rem;
  z-index: 1001;
  opacity: 0;
  transform: translateY(10px);
  transition: all 0.25s ease;
}
.toast.active { opacity: 1; transform: translateY(0); }
</style>
</head>
<body>
<div class="container">
  <header>
    <div class="brand">
      <div class="brand-icon">✈️</div>
      <div class="brand-text">
        <h1>LilyGo T-LoRa Pager</h1>
        <p>Aviation Primary Flight Display & Data Recorder</p>
      </div>
    </div>
    <div class="header-status">
      <button class="btn btn-secondary" onclick="fetchFileList(); fetchStatus();">🔄 Refresh</button>
    </div>
  </header>

  <!-- Live Stats Grid -->
  <div class="stats-grid">
    <div class="stat-card">
      <span class="stat-label">Battery Power</span>
      <div class="stat-value" id="stat-battery">--.-V (--%)</div>
    </div>
    <div class="stat-card">
      <span class="stat-label">GNSS Satellite Fix</span>
      <div class="stat-value" id="stat-gps">Acquiring...</div>
    </div>
    <div class="stat-card">
      <span class="stat-label">Black Box Recorder</span>
      <div class="stat-value" id="stat-recorder">Standby</div>
    </div>
    <div class="stat-card">
      <span class="stat-label">MicroSD Storage</span>
      <div class="stat-value" id="stat-sd">-- MB Free</div>
    </div>
  </div>

  <!-- Action Toolbar -->
  <div class="toolbar">
    <div class="toolbar-actions">
      <input type="text" id="searchInput" class="search-box" placeholder="Search logs (e.g. 202610)..." oninput="filterFiles()">
      <button class="btn btn-secondary" id="btnDownloadSelected" onclick="downloadSelected()" disabled>📥 Download Selected</button>
      <button class="btn btn-danger" id="btnDeleteSelected" onclick="promptDeleteSelected()" disabled>🗑️ Delete Selected</button>
    </div>
    <div class="toolbar-actions">
      <span id="selectedCount" style="font-size:0.85rem; color:var(--text-dim);">0 files selected</span>
    </div>
  </div>

  <!-- Files Table -->
  <div class="table-card">
    <table>
      <thead>
        <tr>
          <th style="width: 40px;"><input type="checkbox" id="selectAll" onchange="toggleSelectAll(this)"></th>
          <th>File Name</th>
          <th>Format</th>
          <th>Size</th>
          <th style="text-align: right;">Actions</th>
        </tr>
      </thead>
      <tbody id="filesTableBody">
        <tr><td colspan="5" class="empty-state"><div class="empty-icon">⏳</div>Loading flight records from SD card...</td></tr>
      </tbody>
    </table>
  </div>
</div>

<!-- Delete Confirmation Modal -->
<div class="modal-overlay" id="deleteModal">
  <div class="modal">
    <h3>Confirm File Deletion</h3>
    <p id="deleteModalMessage">Are you sure you want to delete the selected flight records from the SD card? This cannot be undone.</p>
    <div class="modal-actions">
      <button class="btn btn-secondary" onclick="closeDeleteModal()">Cancel</button>
      <button class="btn btn-danger" onclick="confirmDelete()">Confirm Delete</button>
    </div>
  </div>
</div>

<!-- Toast notification -->
<div class="toast" id="toast"></div>

<script>
let g_files = [];
let g_selectedFiles = new Set();
let g_deleteTarget = null; // null for batch, string for single

async function fetchStatus() {
  try {
    const res = await fetch('/api/status');
    const data = await res.json();
    const batText = `${data.battery_volts.toFixed(2)}V (${data.battery_percent}%) ${data.is_charging ? '⚡' : ''}`;
    document.getElementById('stat-battery').innerHTML = batText;
    document.getElementById('stat-battery').style.color = data.is_charging ? 'var(--accent-green)' : (data.battery_percent <= 20 ? 'var(--accent-red)' : 'var(--text-main)');

    const gpsEl = document.getElementById('stat-gps');
    if (data.gps_fixed) {
      gpsEl.innerText = `${data.fix_type === 3 ? '3D Fix' : '2D Fix'} (${data.satellites} Sats)`;
      gpsEl.style.color = 'var(--accent-green)';
    } else {
      gpsEl.innerText = `Searching (${data.satellites} Sats)`;
      gpsEl.style.color = 'var(--accent-amber)';
    }

    const recEl = document.getElementById('stat-recorder');
    if (data.is_recording) {
      recEl.innerHTML = `<span style="color:var(--accent-red)">● REC (${data.record_count})</span>`;
    } else {
      recEl.innerText = 'Standby (Idle)';
    }

    document.getElementById('stat-sd').innerText = `${data.sd_free_mb} MB Free / ${data.sd_total_mb} MB`;
  } catch(e) {
    console.warn("Status fetch failed:", e);
  }
}

async function fetchFileList() {
  try {
    const res = await fetch('/api/list');
    g_files = await res.json();
    g_selectedFiles.clear();
    updateSelectionUI();
    renderTable(g_files);
  } catch (e) {
    document.getElementById('filesTableBody').innerHTML = 
      `<tr><td colspan="5" class="empty-state"><div class="empty-icon">⚠️</div>Failed to read flight logs from SD card.</td></tr>`;
  }
}

function formatBytes(bytes) {
  if (bytes === 0) return '0 B';
  const k = 1024;
  const sizes = ['B', 'KB', 'MB', 'GB'];
  const i = Math.floor(Math.log(bytes) / Math.log(k));
  return parseFloat((bytes / Math.pow(k, i)).toFixed(1)) + ' ' + sizes[i];
}

function renderTable(files) {
  const tbody = document.getElementById('filesTableBody');
  if (!files || files.length === 0) {
    tbody.innerHTML = `<tr><td colspan="5" class="empty-state"><div class="empty-icon">📂</div>No flight logs recorded yet. Press "Q" to start recording!</td></tr>`;
    return;
  }

  let html = '';
  files.forEach(f => {
    const isKml = f.name.toLowerCase().endsWith('.kml');
    const badgeClass = isKml ? 'badge-kml' : 'badge-csv';
    const typeLabel = isKml ? 'Google Earth KML' : 'CSV Black Box';
    const icon = isKml ? '🗺️' : '📊';
    const isChecked = g_selectedFiles.has(f.name) ? 'checked' : '';

    html += `<tr>
      <td><input type="checkbox" value="${f.name}" ${isChecked} onchange="toggleSelectFile('${f.name}', this.checked)"></td>
      <td>
        <div class="file-name"><span>${icon}</span> <span>${f.name}</span></div>
      </td>
      <td><span class="badge ${badgeClass}">${typeLabel}</span></td>
      <td>${formatBytes(f.size)}</td>
      <td>
        <div class="actions-cell">
          <a href="/download?file=${encodeURIComponent(f.path)}" class="btn btn-secondary" title="Download to computer / phone">📥 Download</a>
          ${(!isKml && !f.has_kml) ? `<button class="btn btn-primary" onclick="convertKml('${f.name}')" title="Generate Google Earth 3D KML">🗺️ To KML</button>` : ''}
          <button class="btn btn-danger" onclick="promptDeleteSingle('${f.name}')" title="Delete record">🗑️</button>
        </div>
      </td>
    </tr>`;
  });
  tbody.innerHTML = html;
}

function filterFiles() {
  const query = document.getElementById('searchInput').value.toLowerCase().trim();
  const filtered = g_files.filter(f => f.name.toLowerCase().includes(query));
  renderTable(filtered);
}

function toggleSelectAll(masterCb) {
  const checked = masterCb.checked;
  g_selectedFiles.clear();
  if (checked) {
    g_files.forEach(f => g_selectedFiles.add(f.name));
  }
  updateSelectionUI();
  filterFiles();
}

function toggleSelectFile(fileName, isChecked) {
  if (isChecked) {
    g_selectedFiles.add(fileName);
  } else {
    g_selectedFiles.delete(fileName);
  }
  updateSelectionUI();
}

function updateSelectionUI() {
  const count = g_selectedFiles.size;
  document.getElementById('selectedCount').innerText = `${count} of ${g_files.length} selected`;
  document.getElementById('btnDownloadSelected').disabled = (count === 0);
  document.getElementById('btnDeleteSelected').disabled = (count === 0);
  const master = document.getElementById('selectAll');
  master.checked = (g_files.length > 0 && count === g_files.length);
}

function promptDeleteSingle(fileName) {
  g_deleteTarget = fileName;
  document.getElementById('deleteModalMessage').innerText = `Are you sure you want to delete "${fileName}" from the SD card?`;
  document.getElementById('deleteModal').classList.add('active');
}

function promptDeleteSelected() {
  if (g_selectedFiles.size === 0) return;
  g_deleteTarget = null;
  document.getElementById('deleteModalMessage').innerText = `Are you sure you want to permanently delete ${g_selectedFiles.size} selected flight record(s)?`;
  document.getElementById('deleteModal').classList.add('active');
}

function closeDeleteModal() {
  document.getElementById('deleteModal').classList.remove('active');
  g_deleteTarget = null;
}

async function confirmDelete() {
  closeDeleteModal();
  let filesToDelete = [];
  if (g_deleteTarget) {
    filesToDelete.push(g_deleteTarget);
  } else {
    filesToDelete = Array.from(g_selectedFiles);
  }

  showToast(`Deleting ${filesToDelete.length} file(s)...`);

  try {
    const res = await fetch('/api/delete', {
      method: 'POST',
      headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      body: 'files=' + encodeURIComponent(filesToDelete.join(','))
    });
    const result = await res.json();
    if (result.success) {
      showToast(`Successfully deleted ${result.deleted_count} file(s)`);
      fetchFileList();
      fetchStatus();
    } else {
      showToast(`Error deleting files: ${result.error || 'Failed'}`);
    }
  } catch(e) {
    showToast("Network error deleting files");
  }
}

async function convertKml(csvName) {
  showToast(`Converting "${csvName}" to Google Earth KML...`);
  try {
    const res = await fetch('/api/convert', {
      method: 'POST',
      headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      body: 'file=' + encodeURIComponent(csvName)
    });
    const result = await res.json();
    if (result.success) {
      showToast("KML file created successfully!");
      fetchFileList();
    } else {
      showToast(`Conversion failed: ${result.error || 'Unknown error'}`);
    }
  } catch(e) {
    showToast("Network error during KML conversion");
  }
}

function downloadSelected() {
  if (g_selectedFiles.size === 0) return;
  showToast(`Starting download of ${g_selectedFiles.size} file(s)...`);
  g_selectedFiles.forEach((filename, i) => {
    setTimeout(() => {
      const a = document.createElement('a');
      a.href = `/download?file=${encodeURIComponent(filename)}`;
      a.download = filename;
      document.body.appendChild(a);
      a.click();
      document.body.removeChild(a);
    }, i * 400); // Stagger downloads slightly
  });
}

function showToast(msg) {
  const toast = document.getElementById('toast');
  toast.innerText = msg;
  toast.classList.add('active');
  setTimeout(() => toast.classList.remove('active'), 3200);
}

// Initial load & periodic background telemetry sync
fetchFileList();
fetchStatus();
setInterval(fetchStatus, 3000);
</script>
</body>
</html>
)rawliteral";

FlightWebServer::FlightWebServer()
    : m_running(false),
      m_server(nullptr),
      m_ap_ip(192, 168, 4, 1) {
}

FlightWebServer::~FlightWebServer() {
    stop();
}

bool FlightWebServer::begin() {
    if (m_running) return true;

    Serial.println("\n[WiFi] Starting SoftAP for Flight Data Recorder...");

    WiFi.mode(WIFI_AP);
    IPAddress gateway(192, 168, 4, 1);
    IPAddress subnet(255, 255, 255, 0);
    WiFi.softAPConfig(m_ap_ip, gateway, subnet);

    bool ap_ok = WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD, WIFI_AP_CHANNEL, 0, WIFI_AP_MAX_CONN);
    if (!ap_ok) {
        Serial.println("[WiFi] Error: Failed to start SoftAP");
        return false;
    }

    m_ap_ip = WiFi.softAPIP();
    Serial.printf("[WiFi] SoftAP started! SSID: %s | IP: %s\n", 
                  WIFI_AP_SSID, m_ap_ip.toString().c_str());

    // Initialize mDNS responder (http://tlora-pfd.local or http://tlora.local)
    if (MDNS.begin("tlora-pfd")) {
        MDNS.addService("http", "tcp", WIFI_WEB_PORT);
        Serial.println("[WiFi] mDNS responder started: http://tlora-pfd.local");
    }

    // Launch WebServer
    if (m_server) {
        delete m_server;
    }
    m_server = new WebServer(WIFI_WEB_PORT);
    setupRoutes();
    m_server->begin();
    Serial.printf("[WiFi] Web Server running at http://%s:%d\n", 
                  m_ap_ip.toString().c_str(), WIFI_WEB_PORT);

    m_running = true;
    g_flight.wifi_enabled = true;
    strncpy(g_flight.wifi_ip, m_ap_ip.toString().c_str(), sizeof(g_flight.wifi_ip) - 1);
    strncpy(g_flight.wifi_ssid, WIFI_AP_SSID, sizeof(g_flight.wifi_ssid) - 1);

    return true;
}

void FlightWebServer::stop() {
    if (!m_running) return;

    Serial.println("[WiFi] Stopping Web Server & Wi-Fi Radio...");
    if (m_server) {
        m_server->stop();
        delete m_server;
        m_server = nullptr;
    }
    MDNS.end();
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);

    m_running = false;
    g_flight.wifi_enabled = false;
    Serial.println("[WiFi] Wi-Fi Radio OFF (Power Saved).");
}

bool FlightWebServer::toggle() {
    if (m_running) {
        stop();
        return false;
    } else {
        return begin();
    }
}

void FlightWebServer::loop() {
    if (m_running && m_server) {
        m_server->handleClient();
    }
}

void FlightWebServer::setupRoutes() {
    if (!m_server) return;

    m_server->on("/", HTTP_GET, [this]() { handleRoot(); });
    m_server->on("/api/list", HTTP_GET, [this]() { handleFileList(); });
    m_server->on("/api/status", HTTP_GET, [this]() { handleStatus(); });
    m_server->on("/download", HTTP_GET, [this]() { handleDownload(); });
    m_server->on("/api/delete", HTTP_POST, [this]() { handleDelete(); });
    m_server->on("/api/convert", HTTP_POST, [this]() { handleConvertKml(); });
    m_server->onNotFound([this]() { handleNotFound(); });
}

void FlightWebServer::handleRoot() {
    if (!m_server) return;
    m_server->sendHeader("Cache-Control", "no-cache");
    m_server->send_P(200, "text/html", PAGE_HTML);
}

void FlightWebServer::handleStatus() {
    if (!m_server) return;

    uint64_t total_bytes = SD.totalBytes();
    uint64_t used_bytes = SD.usedBytes();
    uint32_t total_mb = (uint32_t)(total_bytes / (1024 * 1024));
    uint32_t used_mb = (uint32_t)(used_bytes / (1024 * 1024));
    uint32_t free_mb = (total_mb > used_mb) ? (total_mb - used_mb) : 0;

    char json[320];
    snprintf(json, sizeof(json),
             "{\"battery_volts\":%.2f,\"battery_percent\":%d,\"is_charging\":%s,"
             "\"gps_fixed\":%s,\"fix_type\":%d,\"satellites\":%d,\"satellites_visible\":%d,"
             "\"is_recording\":%s,\"record_count\":%lu,\"sd_mounted\":%s,"
             "\"sd_total_mb\":%lu,\"sd_used_mb\":%lu,\"sd_free_mb\":%lu}",
             g_flight.battery_volts,
             g_flight.battery_percent,
             g_flight.is_charging ? "true" : "false",
             g_flight.gps_fixed ? "true" : "false",
             g_flight.fix_type,
             g_flight.satellites,
             g_flight.satellites_visible,
             g_flight.is_recording ? "true" : "false",
             (unsigned long)g_flight.log_count,
             g_flight.sd_mounted ? "true" : "false",
             (unsigned long)total_mb,
             (unsigned long)used_mb,
             (unsigned long)free_mb);

    m_server->sendHeader("Content-Type", "application/json");
    m_server->sendHeader("Cache-Control", "no-cache");
    m_server->send(200, "application/json", json);
}

void FlightWebServer::handleFileList() {
    if (!m_server) return;

    if (!g_flight.sd_mounted && !instance.installSD()) {
        m_server->send(500, "application/json", "[]");
        return;
    }

    BusGuard bus_guard; // perf-fix2.1
    File dir = SD.open(RECORDER_LOG_DIR);
    if (!dir || !dir.isDirectory()) {
        m_server->send(200, "application/json", "[]");
        return;
    }

    // Build JSON array of files in /flight_logs
    String json = "[";
    bool first = true;

    // Collect list of names to check for paired KML files
    std::vector<String> file_names;
    std::vector<size_t> file_sizes;

    File entry = dir.openNextFile();
    while (entry) {
        if (!entry.isDirectory()) {
            const char *raw_name = entry.name();
            const char *base = strrchr(raw_name, '/');
            String fname = base ? (base + 1) : raw_name;
            if (fname.endsWith(".csv") || fname.endsWith(".kml")) {
                file_names.push_back(fname);
                file_sizes.push_back(entry.size());
            }
        }
        entry = dir.openNextFile();
    }
    dir.close();

    for (size_t i = 0; i < file_names.size(); ++i) {
        String fname = file_names[i];
        size_t fsize = file_sizes[i];

        bool has_kml = false;
        if (fname.endsWith(".csv")) {
            String kml_candidate = fname.substring(0, fname.lastIndexOf('.')) + ".kml";
            for (size_t j = 0; j < file_names.size(); ++j) {
                if (file_names[j].equalsIgnoreCase(kml_candidate)) {
                    has_kml = true;
                    break;
                }
            }
        }

        if (!first) json += ",";
        first = false;

        json += "{\"name\":\"" + fname + "\",";
        json += "\"path\":\"" + String(RECORDER_LOG_DIR) + "/" + fname + "\",";
        json += "\"size\":" + String(fsize) + ",";
        json += "\"has_kml\":" + String(has_kml ? "true" : "false") + "}";
    }
    json += "]";

    m_server->sendHeader("Content-Type", "application/json");
    m_server->sendHeader("Cache-Control", "no-cache");
    m_server->send(200, "application/json", json);
}

void FlightWebServer::handleDownload() {
    if (!m_server) return;

    if (!m_server->hasArg("file")) {
        m_server->send(400, "text/plain", "Missing 'file' parameter");
        return;
    }

    String path = m_server->arg("file");
    if (!path.startsWith("/")) {
        path = String(RECORDER_LOG_DIR) + "/" + path;
    }

    if (!SD.exists(path)) {
        m_server->send(404, "text/plain", "File not found on SD card");
        return;
    }

    BusGuard bus_guard; // perf-fix2.1: held across streamFile (same task as pushes,
                        // but keeps Core 0 writer/KML tasks off the bus meanwhile)
    File dl = SD.open(path, FILE_READ);
    if (!dl) {
        m_server->send(500, "text/plain", "Failed to open file for download");
        return;
    }

    String mime = "application/octet-stream";
    if (path.endsWith(".csv")) {
        mime = "text/csv";
    } else if (path.endsWith(".kml")) {
        mime = "application/vnd.google-earth.kml+xml";
    }

    String fname = path.substring(path.lastIndexOf('/') + 1);
    m_server->sendHeader("Content-Disposition", "attachment; filename=\"" + fname + "\"");
    m_server->streamFile(dl, mime);
    dl.close();
}

void FlightWebServer::handleDelete() {
    if (!m_server) return;

    if (!m_server->hasArg("files")) {
        m_server->send(400, "application/json", "{\"success\":false,\"error\":\"No files specified\"}");
        return;
    }

    BusGuard bus_guard; // perf-fix2.1
    String filesParam = m_server->arg("files");
    int deleted = 0;
    int start = 0;

    while (start < filesParam.length()) {
        int comma = filesParam.indexOf(',', start);
        String name = (comma == -1) ? filesParam.substring(start) : filesParam.substring(start, comma);
        name.trim();

        if (name.length() > 0) {
            String fullPath = name.startsWith("/") ? name : (String(RECORDER_LOG_DIR) + "/" + name);
            if (SD.exists(fullPath)) {
                if (SD.remove(fullPath)) {
                    deleted++;
                    Serial.printf("[Web] Deleted file from SD: %s\n", fullPath.c_str());
                } else {
                    Serial.printf("[Web] Error deleting file: %s\n", fullPath.c_str());
                }
            }
        }

        if (comma == -1) break;
        start = comma + 1;
    }

    m_server->sendHeader("Content-Type", "application/json");
    m_server->send(200, "application/json", "{\"success\":true,\"deleted_count\":" + String(deleted) + "}");
}

void FlightWebServer::handleConvertKml() {
    if (!m_server) return;

    if (!m_server->hasArg("file")) {
        m_server->send(400, "application/json", "{\"success\":false,\"error\":\"Missing 'file' parameter\"}");
        return;
    }

    String fname = m_server->arg("file");
    String csvPath = fname.startsWith("/") ? fname : (String(RECORDER_LOG_DIR) + "/" + fname);

    if (!csvPath.endsWith(".csv")) {
        m_server->send(400, "application/json", "{\"success\":false,\"error\":\"File is not a CSV\"}");
        return;
    }

    if (!SD.exists(csvPath)) {
        m_server->send(404, "application/json", "{\"success\":false,\"error\":\"CSV file does not exist\"}");
        return;
    }

    String kmlPath = csvPath.substring(0, csvPath.lastIndexOf('.')) + ".kml";
    Serial.printf("[Web] Manual KML conversion requested: %s -> %s\n", csvPath.c_str(), kmlPath.c_str());

    bool ok = g_logger.convertCsvToKml(csvPath.c_str(), kmlPath.c_str());
    if (ok) {
        m_server->send(200, "application/json", "{\"success\":true,\"kml\":\"" + kmlPath + "\"}");
    } else {
        m_server->send(500, "application/json", "{\"success\":false,\"error\":\"KML conversion failed\"}");
    }
}

void FlightWebServer::handleNotFound() {
    if (!m_server) return;
    m_server->send(404, "text/plain", "404 Not Found");
}
