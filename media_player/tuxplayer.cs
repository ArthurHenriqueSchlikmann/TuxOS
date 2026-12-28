using Terminal.Gui.App;
using Terminal.Gui.ViewBase;
using Terminal.Gui.Views;
namespace TuxOSTools;
class MediaPlayer {
    public static void Main() {
        using IApplication app = Application.Create();
        app.Init();
        using Window janela = new() {
            Title = "TuxOS Player"
        };
        Label label = new() {
            Text = "TuxPlayer pronto.",
            X = Pos.Center(),
            Y = Pos.Center()
        };
            
        janela.Add(label);
        app.Run(janela);
        app.Dispose();
    }
    private void ConexaoMPV() {

    }

}