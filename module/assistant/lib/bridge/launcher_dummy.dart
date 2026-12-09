import '/common.dart';
import '/bridge/library_dummy.dart';
import '/bridge/client.dart';

// ----------------

class Launcher {

  // #region utility

  static Future<List<String>> launch(
    Client       client,
    Library      library,
    String       script,
    List<String> argument,
  ) async {
    throw UnsupportedException();
  }

  // #endregion

}
