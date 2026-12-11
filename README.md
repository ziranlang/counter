# Counter

A reactive counter button whose initial value is read from application data and
whose clicks double and persist its value. Properties remain reactive and each
counter instance owns its state.

The C implementation and captured callbacks compile directly into portable ZX.
The TSX entry supplies public types and the application's data access functions;
it needs no Counter native provider or WebAssembly build.
