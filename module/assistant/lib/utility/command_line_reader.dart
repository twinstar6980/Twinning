import '/common.dart';
import '/utility/convert_helper.dart';
import '/dependency/package/collection.dart' as lib;

// ----------------

class CommandLineReader {

  // #region constructor

  List<String> _view;

  Integer _position;

  // ----------------

  CommandLineReader(
    List<String> view,
  ) :
    this._view = view,
    this._position = 0;

  // #endregion

  // #region query

  Boolean done(
  ) {
    return !(0 <= this._position && this._position < this._view.length);
  }

  Boolean check(
    String name,
  ) {
    var state = !this.done() && this._view[this._position] == name;
    if (state) {
      this._position++;
    }
    return state;
  }

  // ----------------

  Boolean nextBoolean(
  ) {
    return this.nextString().selfLet((it) => ConvertHelper.parseBooleanFromString(it));
  }

  Integer nextInteger(
  ) {
    return this.nextString().selfLet((it) => ConvertHelper.parseIntegerFromString(it));
  }

  Floater nextFloater(
  ) {
    return this.nextString().selfLet((it) => ConvertHelper.parseFloaterFromString(it));
  }

  String nextString(
  ) {
    assertTest(!this.done());
    var value = this._view[this._position];
    this._position++;
    return value;
  }

  List<String> nextStringList(
  ) {
    var value = this._view.slice(this._position);
    this._position = this._view.length;
    return value;
  }

  // #endregion

}
