{
	lib,
	stdenv,
	fetchFromGitHub,
	cmake,
	notcurses,
}:

stdenv.mkDerivation (finalAttrs: {
	pname = "tempest";
	version = "1.0.2";

	src = fetchFromGitHub {
		owner = "Feeeeddmmmeee";
		repo = "tempest";
		rev = "v${finalAttrs.version}";
		sha256 = "sha256-WrSt9SYDGFFXQtPMP64OxSpwswXef+scvBpdEmu8I94=";
	};

	nativeBuildInputs = [ cmake ];
	buildInputs = [ notcurses ];
	
	meta = {
		description = "A thunderstorm simulation in your terminal!";
		homepage = "https://github.com/Feeeeddmmmeee/tempest";
		license = lib.licenses.mit;
		platforms = lib.platforms.unix;
		# maintainers = with lib.maintainers; [ feeeeddmmmeee ];
		mainProgram = "tempest";
	};
})
