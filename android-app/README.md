# Multrix — Android

Este diretório contém o aplicativo Android do **Multrix**, a interface móvel do projeto multiplataforma.

## Estado atual

O aplicativo Android está em fase de scaffold. A estrutura de interface, integração inicial com a biblioteca nativa e seleção de armazenamento estão em desenvolvimento. Os recursos completos de edição de imagem em camadas, conversão de áudio/vídeo e gerenciamento de arquivos compactados ainda não estão implementados.

## Requisitos

- Android 7.0 (API 24) ou superior.
- Android SDK configurado para compilar o projeto.
- Android NDK e CMake para compilar a biblioteca nativa.
- Java e Gradle compatíveis com as versões definidas nos arquivos de build do repositório.

## Armazenamento

O aplicativo usa o armazenamento privado do próprio app para as pastas internas, sem pedir acesso amplo a todos os arquivos. Para uma pasta compartilhada ou no cartão SD, o usuário escolhe explicitamente o destino pelo Storage Access Framework (SAF). O acesso concedido pelo usuário é persistido pelo Android. A criação das pastas de mídia não significa que todos os fluxos de importação/exportação já estejam conectados a esses destinos.

## Permissões e privacidade

O manifesto declara permissões opcionais para câmera, microfone, localização, contatos, Wi-Fi e Bluetooth. Não solicita MANAGE_EXTERNAL_STORAGE nem permissões de armazenamento legado. As permissões sensíveis são solicitadas durante a execução por uma ação explícita na interface. O usuário pode negar ou revogar essas permissões nas configurações do Android.

- Proximidade e temperatura não possuem uma permissão Android universal dedicada; o aplicativo precisa consultar a disponibilidade real dos sensores.
- A presença de uma permissão no manifesto não significa que a funcionalidade correspondente esteja implementada.
- O aplicativo deve solicitar apenas permissões necessárias ao recurso que o usuário escolher e explicar sua finalidade.
- O armazenamento privado do app não exige permissão de armazenamento; pastas externas são acessadas por SAF com consentimento do usuário.

## Integração nativa

A aplicação Kotlin comunica-se com a engine C/C++ por JNI através da biblioteca nativa Multrix. A engine deve validar entradas, tratar erros e não assumir propriedade de descritores de arquivo emprestados pelo Android.

## Compilação

A partir da raiz do repositório, use o wrapper Gradle incluído:

```bash
./gradlew -p android-app assembleDebug
```

No Windows:

```bat
gradlew.bat -p android-app assembleDebug
```

O APK gerado é um artefato de desenvolvimento. Uma compilação bem-sucedida não substitui testes em dispositivos reais, verificação de permissões, compatibilidade de ABI ou validação de recursos.

## Estrutura relacionada

- `app/`: código Kotlin, manifesto e recursos Android.
- `../core-engine/`: interface e implementação da engine nativa.
- `../.github/workflows/`: automação de build e CI.

Consulte o [README principal](../README.md) para arquitetura, plataformas suportadas, segurança e estado geral do projeto.
