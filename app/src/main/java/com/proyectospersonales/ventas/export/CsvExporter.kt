package com.proyectospersonales.ventas.export

import com.proyectospersonales.ventas.data.Sale
import com.proyectospersonales.ventas.util.Money
import java.time.Instant
import java.time.ZoneId
import java.time.format.DateTimeFormatter

object CsvExporter {
    /** Marca de orden de bytes para que Excel interprete bien los acentos (UTF-8). */
    private const val BOM = "﻿"
    private const val NEWLINE = "\r\n"
    private val HEADER = listOf(
        "Fecha", "Artículo", "Piezas", "Costo unitario", "Total", "Método de pago", "Comentarios",
    )
    private val DATE_FORMAT = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm")

    fun buildCsv(sales: List<Sale>, zone: ZoneId = ZoneId.systemDefault()): String {
        val out = StringBuilder(BOM)
        out.append(HEADER.joinToString(",")).append(NEWLINE)
        for (sale in sales) {
            val row = listOf(
                Instant.ofEpochMilli(sale.createdAt).atZone(zone).format(DATE_FORMAT),
                sale.article,
                sale.pieces.toString(),
                Money.formatPlain(sale.unitCostCents),
                Money.formatPlain(sale.totalCents),
                sale.paymentMethod.label,
                sale.comments,
            )
            out.append(row.joinToString(",") { escape(it) }).append(NEWLINE)
        }
        return out.toString()
    }

    /** Entrecomilla el valor si contiene comas, comillas o saltos de línea. */
    internal fun escape(value: String): String =
        if (value.any { it == ',' || it == '"' || it == '\n' || it == '\r' }) {
            "\"" + value.replace("\"", "\"\"") + "\""
        } else {
            value
        }
}
