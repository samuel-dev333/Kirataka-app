using System;
using System.Windows.Forms;

namespace Kirataka.Desktop;

internal static class Program {
  [STAThread]
  private static void Main() {
    ApplicationConfiguration.Initialize();
    Application.Run(new MainForm());
  }
}
internal sealed class MainForm : Form {
  public MainForm() {
    Text = "Kirataka";
    Width = 1100;
    Height = 720;
    StartPosition = FormStartPosition.CenterScreen;
    Controls.Add(new Label {
      Dock = DockStyle.Fill,
      Text = "Kirataka — estrutura inicial do estúdio multimídia offline",
      TextAlign = System.Drawing.ContentAlignment.MiddleCenter
    });
  }
}
