// sea_sector.dll links three module objects (three 0x0b/8447 Rich entries).
// The second and third translation units contribute no live module code; the
// reference's unreferenced helper leaves dead month-name data in .data and its
// CRT references pull the extra library objects recorded in notes/sea_sector.md.
// This empty object keeps the module-object count at three.
