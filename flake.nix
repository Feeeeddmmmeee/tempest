{
	description = "A thunderstorm simulation in your terminal!";
	inputs = {
		nixpkgs.url = "github:NixOs/nixpkgs/nixpkgs-unstable";
	};

	outputs = { self, nixpkgs }:
		let
			systems = [ "x86_64-linux" "aarch64-linux" "aarch64-darwin"];
			forAllSystems = nixpkgs.lib.genAttrs systems;
		in {
			packages = forAllSystems (system : {
				default = nixpkgs.legacyPackages.${system}.callPackage
					./packaging/nix/package.nix { };
			});
		};
}
