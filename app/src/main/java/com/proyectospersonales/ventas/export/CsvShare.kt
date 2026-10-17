package com.proyectospersonales.ventas.export

import android.content.Context
import android.content.Intent
import androidx.core.content.FileProvider
import com.proyectospersonales.ventas.data.Sale
import java.io.File
import java.time.LocalDate

object CsvShare {
    /** Escribe el CSV en la caché de la app y devuelve el selector "Compartir" para enviarlo. */
    fun createShareIntent(context: Context, sales: List<Sale>): Intent {
        val dir = File(context.cacheDir, "exports").apply { mkdirs() }
        val file = File(dir, "ventas_${LocalDate.now()}.csv")
        file.writeText(CsvExporter.buildCsv(sales), Charsets.UTF_8)

        val uri = FileProvider.getUriForFile(context, "${context.packageName}.fileprovider", file)
        val send = Intent(Intent.ACTION_SEND).apply {
            type = "text/csv"
            putExtra(Intent.EXTRA_STREAM, uri)
            putExtra(Intent.EXTRA_SUBJECT, "Registro de ventas")
            addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION)
        }
        return Intent.createChooser(send, "Exportar ventas")
    }
}
