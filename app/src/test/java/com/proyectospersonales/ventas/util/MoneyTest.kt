package com.proyectospersonales.ventas.util

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNull
import org.junit.Test

class MoneyTest {
    @Test
    fun parseCents_acceptsDotAndComma() {
        assertEquals(1250L, Money.parseCents("12.5"))
        assertEquals(1250L, Money.parseCents("12,50"))
        assertEquals(1200L, Money.parseCents("12"))
        assertEquals(0L, Money.parseCents("0"))
        assertEquals(500L, Money.parseCents("5."))
        assertEquals(50L, Money.parseCents(".5"))
        assertEquals(1005L, Money.parseCents(" 10.05 "))
    }

    @Test
    fun parseCents_rejectsInvalidInput() {
        assertNull(Money.parseCents(""))
        assertNull(Money.parseCents("."))
        assertNull(Money.parseCents("abc"))
        assertNull(Money.parseCents("-5"))
        assertNull(Money.parseCents("1.234"))
        assertNull(Money.parseCents("1.2.3"))
        assertNull(Money.parseCents("1234567890"))
    }

    @Test
    fun sanitizeInput_keepsDigitsAndOneSeparator() {
        assertEquals("12.34", Money.sanitizeInput("12,345"))
        assertEquals("1.23", Money.sanitizeInput("1.2.3"))
        assertEquals("", Money.sanitizeInput("abc"))
        assertEquals("12.5", Money.sanitizeInput("1a2,5"))
        assertEquals("123456789", Money.sanitizeInput("1234567890"))
        assertEquals(".5", Money.sanitizeInput(".5"))
    }

    @Test
    fun format_usesDollarSignAndThousandsSeparator() {
        assertEquals("$0.00", Money.format(0))
        assertEquals("$0.05", Money.format(5))
        assertEquals("$75.00", Money.format(7500))
        assertEquals("$1,234.50", Money.format(123450))
        assertEquals("$1,000,000.00", Money.format(100_000_000))
    }

    @Test
    fun formatPlain_hasNoSymbolNorSeparators() {
        assertEquals("1234.50", Money.formatPlain(123450))
        assertEquals("0.05", Money.formatPlain(5))
    }

    @Test
    fun formatPlain_roundTripsThroughParse() {
        for (cents in listOf(0L, 1L, 99L, 100L, 123456L, 99_999_999_999L / 100)) {
            assertEquals(cents, Money.parseCents(Money.formatPlain(cents)))
        }
    }
}
