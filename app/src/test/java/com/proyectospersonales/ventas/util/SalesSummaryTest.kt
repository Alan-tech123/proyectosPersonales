package com.proyectospersonales.ventas.util

import com.proyectospersonales.ventas.data.PaymentMethod
import com.proyectospersonales.ventas.data.Sale
import java.time.Instant
import java.time.LocalDate
import java.time.ZoneOffset
import org.junit.Assert.assertEquals
import org.junit.Test

class SalesSummaryTest {
    private val utc = ZoneOffset.UTC

    private fun sale(
        at: String,
        pieces: Int,
        costCents: Long,
        method: PaymentMethod = PaymentMethod.EFECTIVO,
    ) = Sale(
        article = "Artículo",
        pieces = pieces,
        unitCostCents = costCents,
        paymentMethod = method,
        createdAt = Instant.parse(at).toEpochMilli(),
    )

    @Test
    fun totalCents_isPiecesTimesUnitCost() {
        assertEquals(7500L, sale("2024-03-05T10:00:00Z", 3, 2500).totalCents)
    }

    @Test
    fun summarizeDay_addsOnlyThatDayAndSplitsByMethod() {
        val sales = listOf(
            sale("2024-03-05T18:00:00Z", 2, 1000, PaymentMethod.EFECTIVO),
            sale("2024-03-05T09:00:00Z", 1, 5000, PaymentMethod.TARJETA),
            sale("2024-03-05T08:00:00Z", 3, 100, PaymentMethod.EFECTIVO),
            sale("2024-03-04T20:00:00Z", 1, 99900, PaymentMethod.TRANSFERENCIA),
        )
        val summary = summarizeDay(sales, LocalDate.of(2024, 3, 5), utc)
        assertEquals(3, summary.count)
        assertEquals(7300L, summary.totalCents)
        assertEquals(2300L, summary.byMethod[PaymentMethod.EFECTIVO])
        assertEquals(5000L, summary.byMethod[PaymentMethod.TARJETA])
        assertEquals(0L, summary.byMethod[PaymentMethod.TRANSFERENCIA])
    }

    @Test
    fun summarizeDay_emptyDayIsZero() {
        val summary = summarizeDay(emptyList(), LocalDate.of(2024, 3, 5), utc)
        assertEquals(0, summary.count)
        assertEquals(0L, summary.totalCents)
    }

    @Test
    fun groupByDay_sortsDaysNewestFirstKeepingOrderInsideEachDay() {
        val first = sale("2024-03-05T18:00:00Z", 1, 100)
        val second = sale("2024-03-05T09:00:00Z", 1, 200)
        val older = sale("2024-03-03T12:00:00Z", 1, 300)
        val groups = groupByDay(listOf(older, first, second), utc)
        assertEquals(listOf(LocalDate.of(2024, 3, 5), LocalDate.of(2024, 3, 3)), groups.map { it.date })
        assertEquals(listOf(first, second), groups[0].sales)
        assertEquals(listOf(older), groups[1].sales)
    }

    @Test
    fun dayLabel_usesTodayYesterdayOrSpanishDate() {
        val today = LocalDate.of(2024, 3, 20)
        assertEquals("Hoy", dayLabel(today, today))
        assertEquals("Ayer", dayLabel(today.minusDays(1), today))
        assertEquals("Martes 5 de marzo", dayLabel(LocalDate.of(2024, 3, 5), today))
        assertEquals("Domingo 31 de diciembre de 2023", dayLabel(LocalDate.of(2023, 12, 31), today))
    }

    @Test
    fun labels_handleSingularAndPlural() {
        assertEquals("1 pieza", piezasLabel(1))
        assertEquals("3 piezas", piezasLabel(3))
        assertEquals("1 venta", ventasLabel(1))
        assertEquals("0 ventas", ventasLabel(0))
    }
}
