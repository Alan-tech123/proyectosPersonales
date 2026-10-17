package com.proyectospersonales.ventas.export

import com.proyectospersonales.ventas.data.PaymentMethod
import com.proyectospersonales.ventas.data.Sale
import java.time.Instant
import java.time.ZoneOffset
import org.junit.Assert.assertEquals
import org.junit.Assert.assertTrue
import org.junit.Test

class CsvExporterTest {
    private val at = Instant.parse("2024-03-05T14:30:00Z").toEpochMilli()

    @Test
    fun buildCsv_startsWithBomAndHeader() {
        val csv = CsvExporter.buildCsv(emptyList(), ZoneOffset.UTC)
        assertEquals(
            "﻿Fecha,Artículo,Piezas,Costo unitario,Total,Método de pago,Comentarios\r\n",
            csv,
        )
    }

    @Test
    fun buildCsv_writesOneRowPerSale() {
        val sale = Sale(
            id = 1,
            article = "Refresco",
            pieces = 3,
            unitCostCents = 2550,
            paymentMethod = PaymentMethod.TARJETA,
            comments = "Sin hielo",
            createdAt = at,
        )
        val lines = CsvExporter.buildCsv(listOf(sale), ZoneOffset.UTC).split("\r\n")
        assertEquals("2024-03-05 14:30,Refresco,3,25.50,76.50,Tarjeta,Sin hielo", lines[1])
        assertEquals("", lines[2])
    }

    @Test
    fun buildCsv_escapesCommasQuotesAndNewlines() {
        val sale = Sale(
            article = "Pan, dulce",
            pieces = 1,
            unitCostCents = 1000,
            paymentMethod = PaymentMethod.EFECTIVO,
            comments = "Dijo \"gracias\"\ny se fue",
            createdAt = at,
        )
        val csv = CsvExporter.buildCsv(listOf(sale), ZoneOffset.UTC)
        assertTrue(csv.contains("\"Pan, dulce\""))
        assertTrue(csv.contains("\"Dijo \"\"gracias\"\"\ny se fue\""))
    }

    @Test
    fun escape_leavesPlainTextUntouched() {
        assertEquals("Refresco", CsvExporter.escape("Refresco"))
        assertEquals("", CsvExporter.escape(""))
    }
}
