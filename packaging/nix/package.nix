{
	lib,
	stdenv,
	fetchFromGitHub,
	cmake,
	notcurses,
}:

stdenv.mkDerivation (finalAttrs: {
	pname = "tempest";
	version = "1.0.3";

	src = fetchFromGitHub {
		owner = "Feeeeddmmmeee";
		repo = "tempest";
		rev = "v${finalAttrs.version}";
		sha256 = "sha256-oNaY17UKjao7bXQ/RHjVChjZq56ZVwvfi6eh9jcEJko=";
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
