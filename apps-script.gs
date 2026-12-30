// Se pega en Google Sheets: Extensiones > Apps Script
function doPost(e) {
  const d = JSON.parse(e.postData.contents);
  // Evita que un texto se interprete como fórmula en la hoja
  const limpio = v => String(v || '').slice(0, 500).replace(/^[=+@]/, "'$&");

  let direccion = '', mapa = '';
  const lat = Number(d.lat), lon = Number(d.lon);
  if (d.lat && d.lon && isFinite(lat) && isFinite(lon)) {
    mapa = 'https://maps.google.com/?q=' + lat + ',' + lon;
    try {
      const r = Maps.newGeocoder().setLanguage('es').reverseGeocode(lat, lon);
      direccion = r.results[0].formatted_address;
    } catch (err) {}
  }

  SpreadsheetApp.getActiveSpreadsheet().getSheets()[0].appendRow([
    new Date(), limpio(d.calificacion), limpio(d.comentarios),
    d.lat || '', d.lon || '', direccion, mapa
  ]);

  return ContentService.createTextOutput(JSON.stringify({ok: true}))
    .setMimeType(ContentService.MimeType.JSON);
}
