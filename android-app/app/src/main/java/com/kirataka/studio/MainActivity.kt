package com.samuelDev.Kirataka

import android.Manifest
import android.content.Intent
import android.content.pm.PackageManager
import android.net.Uri
import android.os.Build
import android.os.Bundle
import android.os.Environment
import android.provider.Settings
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
import androidx.compose.runtime.remember
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.core.content.ContextCompat
import androidx.documentfile.provider.DocumentFile
import java.io.File

class MainActivity : ComponentActivity() {
  companion object {
    init { System.loadLibrary("kirataka") }
    private val folderNames = listOf("Multrix Vídeo", "Multrix Fotos", "Multrix Áudio")
    private const val PREFS = "multrix_storage"
    private const val PREF_SETUP_ASKED = "setup_asked"
    private const val PREF_DESTINATION = "destination"
    private const val PREF_SD_TREE = "sd_tree_uri"
  }

  private val status = mutableStateOf("Escolha onde deseja armazenar seus arquivos.")
  private val destination = mutableStateOf("internal")
  private val permissionStatus = mutableStateOf("Permissões adicionais ainda não foram solicitadas.")

  override fun onCreate(savedInstanceState: Bundle?) {
    super.onCreate(savedInstanceState)
    val prefs = getSharedPreferences(PREFS, MODE_PRIVATE)
    destination.value = prefs.getString(PREF_DESTINATION, "internal") ?: "internal"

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
      if (Build.VERSION.SDK_INT >= 33) {
        add(Manifest.permission.NEARBY_WIFI_DEVICES)
      }
    }.toTypedArray()

    val featurePermissionLauncher = registerForActivityResult(
      ActivityResultContracts.RequestMultiplePermissions()
    ) { results ->
      val granted = results.count { it.value }
      val total = results.size
      permissionStatus.value = "$" + "{granted} de $" + "{total} permissões concedidas. As demais podem ser autorizadas nas configurações do Android."
    }

    val sdTreePicker = registerForActivityResult(ActivityResultContracts.OpenDocumentTree()) { uri: Uri? ->
      if (uri != null) {
        val flags = Intent.FLAG_GRANT_READ_URI_PERMISSION or Intent.FLAG_GRANT_WRITE_URI_PERMISSION
        contentResolver.takePersistableUriPermission(uri, flags)
        val root = DocumentFile.fromTreeUri(this, uri)
        if (root == null) {
          status.value = "Não foi possível acessar a pasta escolhida no cartão SD."
        } else {
          folderNames.forEach { name -> if (root.findFile(name) == null) root.createDirectory(name) }
          prefs.edit().putString(PREF_SD_TREE, uri.toString())
            .putString(PREF_DESTINATION, "sd").apply()
          destination.value = "sd"
          status.value = "Pastas Multrix criadas/confirmadas no cartão SD."
        }
      } else {
        status.value = "Seleção do cartão SD cancelada."
      }
    }

    fun requestInternalAccess() {
      if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
        if (Environment.isExternalStorageManager()) {
          createInternalFolders()
        } else {
          status.value = "Autorize o acesso aos arquivos para criar as pastas do Multrix."
          val intent = Intent(Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION).apply {
            data = Uri.parse("package:$packageName")
          }
          startActivity(intent)
        }
      } else {
        val permission = Manifest.permission.WRITE_EXTERNAL_STORAGE
        if (ContextCompat.checkSelfPermission(this, permission) == PackageManager.PERMISSION_GRANTED) {
          createInternalFolders()
        } else {
          requestPermissions(arrayOf(permission, Manifest.permission.READ_EXTERNAL_STORAGE), 7101)
        }
      }
    }

    if (!prefs.getBoolean(PREF_SETUP_ASKED, false)) {
      prefs.edit().putBoolean(PREF_SETUP_ASKED, true).apply()
      requestInternalAccess()
    }

    setContent {
      val currentStatus = status.value
      val currentDestination = destination.value
      val currentPermissionStatus = permissionStatus.value
      MaterialTheme {
        Surface(Modifier.fillMaxSize()) {
          Column(Modifier.fillMaxSize().padding(24.dp),
            horizontalAlignment = Alignment.CenterHorizontally,
            verticalArrangement = Arrangement.Center) {
            Text("Multrix", style = MaterialTheme.typography.headlineMedium)
            Text("Armazenamento de mídia", modifier = Modifier.padding(top = 12.dp))
            Text("Destino atual: " + if (currentDestination == "sd") "Cartão SD" else "Armazenamento interno",
              modifier = Modifier.padding(top = 12.dp))
            Button(onClick = { requestInternalAccess() }, modifier = Modifier.padding(top = 16.dp)) {
              Text("Usar armazenamento interno")
            }
            Button(onClick = {
              status.value = "Selecione a pasta raiz do cartão SD no seletor do Android."
              sdTreePicker.launch(null)
            }, modifier = Modifier.padding(top = 8.dp)) {
              Text("Usar cartão SD")
            }
            Button(onClick = { featurePermissionLauncher.launch(featurePermissions) }, modifier = Modifier.padding(top = 16.dp)) {
              Text("Solicitar permissões de recursos")
            }
            Text(currentPermissionStatus, modifier = Modifier.padding(top = 8.dp))
            Text(currentStatus, modifier = Modifier.padding(top = 16.dp))
            Text("Pastas: Multrix Vídeo • Multrix Fotos • Multrix Áudio",
              modifier = Modifier.padding(top = 12.dp))
          }
        }
      }
    }
  }

  override fun onResume() {
    super.onResume()
    if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R && Environment.isExternalStorageManager()) {
      createInternalFolders()
    }
  }

  @Suppress("DEPRECATION")
  override fun onRequestPermissionsResult(requestCode: Int, permissions: Array<out String>, grantResults: IntArray) {
    super.onRequestPermissionsResult(requestCode, permissions, grantResults)
    if (requestCode == 7101) {
      if (grantResults.isNotEmpty() && grantResults[0] == PackageManager.PERMISSION_GRANTED) {
        createInternalFolders()
      } else {
        status.value = "Permissão de armazenamento não concedida."
      }
    }
  }

  private fun createInternalFolders() {
    if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R && !Environment.isExternalStorageManager()) {
      status.value = "Acesso amplo ao armazenamento ainda não foi autorizado."
      return
    }
    val root = File(Environment.getExternalStorageDirectory(), "Multrix")
    val success = root.exists() || root.mkdirs()
    val allCreated = success && folderNames.all { name ->
      val dir = File(root, name)
      dir.exists() || dir.mkdirs()
    }
    if (allCreated) {
      getSharedPreferences(PREFS, MODE_PRIVATE).edit()
        .putString(PREF_DESTINATION, "internal").apply()
      destination.value = "internal"
      status.value = "Pastas criadas/confirmadas em /storage/emulated/0/Multrix."
    } else {
      status.value = "Não foi possível criar todas as pastas. Verifique a permissão e o espaço disponível."
    }
  }
}
