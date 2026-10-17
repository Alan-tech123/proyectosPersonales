package com.proyectospersonales.ventas.util

import java.util.Locale

/** Dinero en centavos (`Long`): captura, validación y formato. */
object Money {
    private const val MAX_INTEGER_DIGITS = 9
    private const val MAX_DECIMALS = 2
    private val PATTERN = Regex("""^(\d{1,$MAX_INTEGER_DIGITS})?(?:\.(\d{0,$MAX_DECIMALS}))?$""")

    /**
     * Limpia lo que el usuario escribe en el campo de costo: solo dígitos y un separador
     * decimal (acepta "." o ","), con máximo 2 decimales.
     */
    fun sanitizeInput(raw: String): String {
        val out = StringBuilder()
        var hasSeparator = false
        var integerDigits = 0
        var decimals = 0
        for (c in raw) {
            when {
                c in '0'..'9' && !hasSeparator && integerDigits < MAX_INTEGER_DIGITS -> {
                    out.append(c)
                    integerDigits++
                }
                c in '0'..'9' && hasSeparator && decimals < MAX_DECIMALS -> {
                    out.append(c)
                    decimals++
                }
                (c == '.' || c == ',') && !hasSeparator -> {
                    out.append('.')
                    hasSeparator = true
                }
            }
        }
        return out.toString()
    }

    /** Convierte "12.5" o "12,50" a centavos (1250). Devuelve `null` si no es un monto válido. */
    fun parseCents(text: String): Long? {
        val match = PATTERN.matchEntire(text.trim().replace(',', '.')) ?: return null
        val whole = match.groupValues[1]
        val fraction = match.groupValues[2]
        if (whole.isEmpty() && fraction.isEmpty()) return null
        val wholeCents = (whole.ifEmpty { "0" }).toLong() * 100
        return wholeCents + fraction.padEnd(MAX_DECIMALS, '0').toLong()
    }

    /** Formato para mostrar en pantalla: `$1,234.50`. */
    fun format(cents: Long): String =
        "\$%,d.%02d".format(Locale.US, cents / 100, cents % 100)

    /** Formato para hojas de cálculo (sin símbolo ni separador de miles): `1234.50`. */
    fun formatPlain(cents: Long): String =
        "%d.%02d".format(Locale.US, cents / 100, cents % 100)
}
