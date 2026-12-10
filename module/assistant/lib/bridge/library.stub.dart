import '/common.dart';
import '/utility/storage_path.dart';

// ----------------

class Library {

  // #region constructor

  // ----------------

  Library(
  ) {
    throw UnsupportedException();
  }

  // #endregion

  // #region access

  Boolean state(
  ) {
    throw UnsupportedException();
  }

  // ----------------

  Future<Void> open(
    StoragePath path,
  ) async {
    throw UnsupportedException();
  }

  Future<Void> close(
  ) async {
    throw UnsupportedException();
  }

  // ----------------

  dynamic symbol(
  ) {
    throw UnsupportedException();
  }

  // #endregion

}
