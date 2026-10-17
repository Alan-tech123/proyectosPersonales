package com.proyectospersonales.ventas.ui

import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.ExperimentalLayoutApi
import androidx.compose.foundation.layout.FlowRow
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.imePadding
import androidx.compose.foundation.layout.navigationBarsPadding
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.lazy.LazyRow
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.text.KeyboardOptions
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.filled.ArrowBack
import androidx.compose.material.icons.filled.Check
import androidx.compose.material.icons.filled.Delete
import androidx.compose.material3.AlertDialog
import androidx.compose.material3.Button
import androidx.compose.material3.Card
import androidx.compose.material3.CardDefaults
import androidx.compose.material3.ExperimentalMaterial3Api
import androidx.compose.material3.FilledTonalIconButton
import androidx.compose.material3.FilterChip
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.LocalTextStyle
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.OutlinedTextField
import androidx.compose.material3.Scaffold
import androidx.compose.material3.SuggestionChip
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.material3.TextButton
import androidx.compose.material3.TopAppBar
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.focus.FocusRequester
import androidx.compose.ui.focus.focusRequester
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.input.ImeAction
import androidx.compose.ui.text.input.KeyboardCapitalization
import androidx.compose.ui.text.input.KeyboardType
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.proyectospersonales.ventas.data.PaymentMethod
import com.proyectospersonales.ventas.data.Sale
import com.proyectospersonales.ventas.util.Money

private const val MAX_PIECES = 99_999

/**
 * Formulario para registrar una venta nueva (`existing == null`) o editar una existente.
 * [onDelete] es `null` cuando la venta es nueva.
 */
@OptIn(ExperimentalMaterial3Api::class, ExperimentalLayoutApi::class)
@Composable
fun SaleFormScreen(
    existing: Sale?,
    articleSuggestions: List<String>,
    onSave: (Sale) -> Unit,
    onDelete: (() -> Unit)?,
    onBack: () -> Unit,
) {
    var article by rememberSaveable { mutableStateOf(existing?.article.orEmpty()) }
    var piecesText by rememberSaveable { mutableStateOf(existing?.pieces?.toString() ?: "1") }
    var costText by rememberSaveable {
        mutableStateOf(existing?.let { Money.formatPlain(it.unitCostCents) }.orEmpty())
    }
    var method by rememberSaveable { mutableStateOf(existing?.paymentMethod ?: PaymentMethod.EFECTIVO) }
    var comments by rememberSaveable { mutableStateOf(existing?.comments.orEmpty()) }
    var triedToSave by rememberSaveable { mutableStateOf(false) }
    var showDeleteDialog by rememberSaveable { mutableStateOf(false) }
    // Evita registrar la venta dos veces si se toca "Guardar" varias veces seguidas.
    var saving by remember { mutableStateOf(false) }

    val pieces = piecesText.toIntOrNull()
    val costCents = Money.parseCents(costText)
    val articleOk = article.isNotBlank()
    val piecesOk = pieces != null && pieces >= 1
    val costOk = costCents != null
    val totalCents = if (pieces != null && pieces >= 1 && costCents != null) pieces * costCents else null

    val matches = remember(article, articleSuggestions) {
        val typed = article.trim()
        articleSuggestions
            .filter { it.contains(typed, ignoreCase = true) && !it.equals(typed, ignoreCase = true) }
            .take(8)
    }

    val focusRequester = remember { FocusRequester() }
    LaunchedEffect(Unit) {
        if (existing == null) focusRequester.requestFocus()
    }

    fun save() {
        triedToSave = true
        if (saving || !articleOk || pieces == null || pieces < 1 || costCents == null) return
        saving = true
        onSave(
            Sale(
                id = existing?.id ?: 0,
                article = article.trim(),
                pieces = pieces,
                unitCostCents = costCents,
                paymentMethod = method,
                comments = comments.trim(),
                createdAt = existing?.createdAt ?: System.currentTimeMillis(),
            ),
        )
    }

    Scaffold(
        modifier = Modifier.imePadding(),
        topBar = {
            TopAppBar(
                title = { Text(if (existing == null) "Nueva venta" else "Editar venta", fontWeight = FontWeight.Bold) },
                navigationIcon = {
                    IconButton(onClick = onBack) {
                        Icon(Icons.AutoMirrored.Filled.ArrowBack, contentDescription = "Volver")
                    }
                },
                actions = {
                    if (onDelete != null) {
                        IconButton(onClick = { showDeleteDialog = true }) {
                            Icon(Icons.Default.Delete, contentDescription = "Eliminar venta")
                        }
                    }
                },
            )
        },
        bottomBar = {
            Surface(tonalElevation = 3.dp) {
                Button(
                    onClick = { save() },
                    modifier = Modifier
                        .navigationBarsPadding()
                        .fillMaxWidth()
                        .padding(16.dp)
                        .height(56.dp),
                ) {
                    Text("Guardar venta", fontSize = 18.sp, fontWeight = FontWeight.SemiBold)
                }
            }
        },
    ) { padding ->
        Column(
            modifier = Modifier
                .padding(padding)
                .verticalScroll(rememberScrollState())
                .padding(16.dp),
            verticalArrangement = Arrangement.spacedBy(16.dp),
        ) {
            Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
                OutlinedTextField(
                    value = article,
                    onValueChange = { article = it },
                    label = { Text("Artículo") },
                    singleLine = true,
                    isError = triedToSave && !articleOk,
                    supportingText = { if (triedToSave && !articleOk) Text("Escribe el nombre del artículo") },
                    keyboardOptions = KeyboardOptions(
                        capitalization = KeyboardCapitalization.Sentences,
                        imeAction = ImeAction.Next,
                    ),
                    modifier = Modifier
                        .fillMaxWidth()
                        .focusRequester(focusRequester),
                )
                if (matches.isNotEmpty()) {
                    LazyRow(horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                        items(matches) { suggestion ->
                            SuggestionChip(
                                onClick = { article = suggestion },
                                label = { Text(suggestion) },
                            )
                        }
                    }
                }
            }

            Row(
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(12.dp),
            ) {
                FilledTonalIconButton(
                    onClick = { piecesText = ((pieces ?: 1) - 1).coerceAtLeast(1).toString() },
                    modifier = Modifier.size(56.dp),
                ) {
                    Text("−", fontSize = 28.sp)
                }
                OutlinedTextField(
                    value = piecesText,
                    onValueChange = { piecesText = it.filter { c -> c in '0'..'9' }.take(5) },
                    label = { Text("Piezas") },
                    singleLine = true,
                    isError = triedToSave && !piecesOk,
                    supportingText = { if (triedToSave && !piecesOk) Text("Mínimo 1 pieza") },
                    textStyle = LocalTextStyle.current.copy(fontSize = 22.sp, textAlign = TextAlign.Center),
                    keyboardOptions = KeyboardOptions(keyboardType = KeyboardType.Number, imeAction = ImeAction.Next),
                    modifier = Modifier.weight(1f),
                )
                FilledTonalIconButton(
                    onClick = { piecesText = ((pieces ?: 0) + 1).coerceAtMost(MAX_PIECES).toString() },
                    modifier = Modifier.size(56.dp),
                ) {
                    Text("+", fontSize = 28.sp)
                }
            }

            OutlinedTextField(
                value = costText,
                onValueChange = { costText = Money.sanitizeInput(it) },
                label = { Text("Costo por pieza") },
                prefix = { Text("$") },
                singleLine = true,
                isError = triedToSave && !costOk,
                supportingText = { if (triedToSave && !costOk) Text("Escribe el costo, por ejemplo 25.50") },
                keyboardOptions = KeyboardOptions(keyboardType = KeyboardType.Decimal, imeAction = ImeAction.Next),
                modifier = Modifier.fillMaxWidth(),
            )

            Card(
                modifier = Modifier.fillMaxWidth(),
                colors = CardDefaults.cardColors(
                    containerColor = MaterialTheme.colorScheme.secondaryContainer,
                    contentColor = MaterialTheme.colorScheme.onSecondaryContainer,
                ),
            ) {
                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .padding(horizontal = 16.dp, vertical = 12.dp),
                    horizontalArrangement = Arrangement.SpaceBetween,
                    verticalAlignment = Alignment.CenterVertically,
                ) {
                    Text("Total", style = MaterialTheme.typography.titleMedium)
                    Text(
                        text = totalCents?.let { Money.format(it) } ?: "—",
                        style = MaterialTheme.typography.headlineMedium,
                        fontWeight = FontWeight.Bold,
                    )
                }
            }

            Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
                Text("Método de pago", style = MaterialTheme.typography.titleSmall)
                FlowRow(
                    horizontalArrangement = Arrangement.spacedBy(8.dp),
                    verticalArrangement = Arrangement.spacedBy(8.dp),
                ) {
                    PaymentMethod.entries.forEach { option ->
                        FilterChip(
                            selected = method == option,
                            onClick = { method = option },
                            label = { Text(option.label, style = MaterialTheme.typography.bodyLarge) },
                            leadingIcon = if (method == option) {
                                { Icon(Icons.Default.Check, contentDescription = null) }
                            } else {
                                null
                            },
                        )
                    }
                }
            }

            OutlinedTextField(
                value = comments,
                onValueChange = { comments = it },
                label = { Text("Comentarios (opcional)") },
                minLines = 2,
                maxLines = 5,
                keyboardOptions = KeyboardOptions(capitalization = KeyboardCapitalization.Sentences),
                modifier = Modifier.fillMaxWidth(),
            )
        }
    }

    if (showDeleteDialog && onDelete != null) {
        AlertDialog(
            onDismissRequest = { showDeleteDialog = false },
            title = { Text("¿Eliminar esta venta?") },
            text = { Text("Se borrará «${existing?.article.orEmpty()}» del registro. Esta acción no se puede deshacer.") },
            confirmButton = {
                TextButton(
                    onClick = {
                        showDeleteDialog = false
                        onDelete()
                    },
                ) {
                    Text("Eliminar")
                }
            },
            dismissButton = {
                TextButton(onClick = { showDeleteDialog = false }) {
                    Text("Cancelar")
                }
            },
        )
    }
}
