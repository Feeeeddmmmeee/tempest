{
	description = "A thunderstorm simulation in your terminal!";
	inputs = {
		nixpkgs.url = "github:NixOs/nixpkgs/nixpkgs-unstable";
	};

	outputs = { self, nixpkgs }:
		let
			forAllSystems = nixpkgs.lib.genAttrs nixpkgs.lib.systems.flakeExposed;
		in {
			packages = forAllSystems (system : {
				default = nixpkgs.legacyPackages.${system}.callPackage
					./packaging/nix/package.nix { };
			});
		};
}
