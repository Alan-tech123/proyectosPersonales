package com.proyectospersonales.ventas.util

import com.proyectospersonales.ventas.data.PaymentMethod
import com.proyectospersonales.ventas.data.Sale
import java.time.Instant
import java.time.LocalDate
import java.time.ZoneId
import java.time.format.DateTimeFormatter
import java.util.Locale

data class DaySummary(
    val count: Int,
    val totalCents: Long,
    val byMethod: Map<PaymentMethod, Long>,
)

data class DayGroup(val date: LocalDate, val sales: List<Sale>)

private val SPANISH = Locale.forLanguageTag("es-MX")
private val TIME_FORMAT = DateTimeFormatter.ofPattern("HH:mm")

fun Sale.localDate(zone: ZoneId = ZoneId.systemDefault()): LocalDate =
    Instant.ofEpochMilli(createdAt).atZone(zone).toLocalDate()

fun Sale.timeLabel(zone: ZoneId = ZoneId.systemDefault()): String =
    Instant.ofEpochMilli(createdAt).atZone(zone).format(TIME_FORMAT)

/** Agrupa las ventas por día (más reciente primero); respeta el orden recibido dentro de cada día. */
fun groupByDay(sales: List<Sale>, zone: ZoneId = ZoneId.systemDefault()): List<DayGroup> =
    sales.groupBy { it.localDate(zone) }
        .map { (date, daySales) -> DayGroup(date, daySales) }
        .sortedByDescending { it.date }

/** Número de ventas y totales de un día, desglosados por método de pago. */
fun summarizeDay(sales: List<Sale>, day: LocalDate, zone: ZoneId = ZoneId.systemDefault()): DaySummary {
    val ofDay = sales.filter { it.localDate(zone) == day }
    return DaySummary(
        count = ofDay.size,
        totalCents = ofDay.sumOf { it.totalCents },
        byMethod = PaymentMethod.entries.associateWith { method ->
            ofDay.filter { it.paymentMethod == method }.sumOf { it.totalCents }
        },
    )
}

/** "Hoy", "Ayer" o "Martes 5 de marzo" (con año si no es el actual). */
fun dayLabel(date: LocalDate, today: LocalDate): String {
    val text = when (date) {
        today -> "Hoy"
        today.minusDays(1) -> "Ayer"
        else -> {
            val pattern = if (date.year == today.year) "EEEE d 'de' MMMM" else "EEEE d 'de' MMMM 'de' yyyy"
            date.format(DateTimeFormatter.ofPattern(pattern, SPANISH))
        }
    }
    return text.replaceFirstChar { it.uppercase() }
}

fun piezasLabel(pieces: Int): String = if (pieces == 1) "1 pieza" else "$pieces piezas"

fun ventasLabel(count: Int): String = if (count == 1) "1 venta" else "$count ventas"
