package com.samuelDev.Multrix

import android.Manifest
import android.content.Intent
import android.net.Uri
import android.os.Build
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.compose.rememberLauncherForActivityResult
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Button
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.runtime.mutableStateOf
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.documentfile.provider.DocumentFile
import java.io.File

class MainActivity : ComponentActivity() {
  companion object {
    init { System.loadLibrary("multrix") }
    private val folderNames = listOf("Multrix Vídeo", "Multrix Fotos", "Multrix Áudio")
    private const val PREFS = "multrix_storage"
    private const val PREF_DESTINATION = "destination"
    private const val PREF_SD_TREE = "sd_tree_uri"
  }

  private val status = mutableStateOf("O armazenamento privado do aplicativo está disponível.")
  private val destination = mutableStateOf("internal")
  private val permissionStatus = mutableStateOf("Permissões opcionais ainda não foram solicitadas.")

  override fun onCreate(savedInstanceState: Bundle?) {
    super.onCreate(savedInstanceState)
    val prefs = getSharedPreferences(PREFS, MODE_PRIVATE)
    destination.value = prefs.getString(PREF_DESTINATION, "internal") ?: "internal"
    createInternalFolders()

    val featurePermissions = buildList {
      add(Manifest.permission.CAMERA)
      add(Manifest.permission.RECORD_AUDIO)
      add(Manifest.permission.ACCESS_COARSE_LOCATION)
      add(Manifest.permission.ACCESS_FINE_LOCATION)
      add(Manifest.permission.READ_CONTACTS)
      if (Build.VERSION.SDK_INT >= 31) {
        add(Manifest.permission.BLUETOOTH_SCAN)
        add(Manifest.permission.BLUETOOTH_CONNECT)
      }
      if (Build.VERSION.SDK_INT >= 33) add(Manifest.permission.NEARBY_WIFI_DEVICES)
    }.toTypedArray()

    val featurePermissionLauncher = registerForActivityResult(
      ActivityResultContracts.RequestMultiplePermissions()
    ) { results ->
      val granted = results.count { it.value }
      permissionStatus.value = "$granted de ${results.size} permissões concedidas."
    }

    val treePicker = registerForActivityResult(ActivityResultContracts.OpenDocumentTree()) { uri: Uri? ->
      if (uri != null) {
        try {
          val flags = Intent.FLAG_GRANT_READ_URI_PERMISSION or Intent.FLAG_GRANT_WRITE_URI_PERMISSION
          contentResolver.takePersistableUriPermission(uri, flags)
          val root = DocumentFile.fromTreeUri(this, uri)
          if (root == null || !root.canWrite()) {
            status.value = "A pasta selecionada não permite gravação."
          } else {
            val missing = folderNames.filter { name ->
              val existing = root.findFile(name)
              existing == null && root.createDirectory(name) == null
            }
            if (missing.isEmpty()) {
              prefs.edit().putString(PREF_SD_TREE, uri.toString())
                .putString(PREF_DESTINATION, "sd").apply()
              destination.value = "sd"
              status.value = "Pastas Multrix criadas/confirmadas no destino selecionado."
            } else {
              status.value = "Não foi possível criar: ${missing.joinToString()}."
            }
          }
        } catch (e: SecurityException) {
          status.value = "O Android não concedeu acesso persistente à pasta selecionada."
        }
      } else {
        status.value = "Seleção de pasta cancelada."
      }
    }

    setContent {
      val currentStatus = status.value
      val currentDestination = destination.value
      val currentPermissionStatus = permissionStatus.value
      MaterialTheme {
        Surface(Modifier.fillMaxSize()) {
          Column(
            Modifier.fillMaxSize().padding(24.dp),
            horizontalAlignment = Alignment.CenterHorizontally,
            verticalArrangement = Arrangement.Center
          ) {
            Text("Multrix", style = MaterialTheme.typography.headlineMedium)
            Text("Armazenamento de mídia", modifier = Modifier.padding(top = 12.dp))
            Text(
              "Destino atual: " + if (currentDestination == "sd") "Pasta selecionada" else "Armazenamento privado do aplicativo",
              modifier = Modifier.padding(top = 12.dp)
            )
            Button(onClick = {
              createInternalFolders()
              prefs.edit().putString(PREF_DESTINATION, "internal").apply()
              destination.value = "internal"
            }, modifier = Modifier.padding(top = 16.dp)) {
              Text("Usar armazenamento privado")
            }
            Button(onClick = {
              status.value = "Selecione uma pasta no armazenamento ou cartão SD."
              treePicker.launch(null)
            }, modifier = Modifier.padding(top = 8.dp)) {
              Text("Selecionar pasta")
            }
            Button(
              onClick = { featurePermissionLauncher.launch(featurePermissions) },
              modifier = Modifier.padding(top = 16.dp)
            ) { Text("Solicitar permissões de recursos") }
            Text(currentPermissionStatus, modifier = Modifier.padding(top = 8.dp))
            Text(currentStatus, modifier = Modifier.padding(top = 16.dp))
            Text("Pastas: Multrix Vídeo • Multrix Fotos • Multrix Áudio",
              modifier = Modifier.padding(top = 12.dp))
          }
        }
      }
    }
  }

  private fun createInternalFolders() {
    val root = File(filesDir, "Multrix")
    val allCreated = (root.exists() || root.mkdirs()) && folderNames.all { name ->
      val dir = File(root, name)
      dir.exists() || dir.mkdirs()
    }
    status.value = if (allCreated) {
      "Pastas criadas no armazenamento privado do aplicativo."
    } else {
      "Não foi possível criar as pastas privadas do Multrix."
    }
  }
}
