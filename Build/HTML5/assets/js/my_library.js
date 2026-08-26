// Глобальная переменная для хранения экземпляра SDK
		var ysdk;
		
		function initSDK() {
			YaGames.init().then(ysdkInstance => {
				ysdk = ysdkInstance;
				console.log("Yandex SDK initialized");
			}).catch(error => {
				console.error("Yandex SDK initialization failed:", error);
			});
		}
		initSDK();
	
		function ShowAdv1(launchCode) {
			console.log('Ad showing');
			if (ysdk && ysdk.adv) {
				Module._SetPauseState(1);
				ysdk.adv.showFullscreenAdv({
					callbacks: {
						onClose: function(wasShown) {
							console.log('Ad was closed', wasShown);
							Module._SetPauseState(0);
							if (launchCode < 1)
							{
								Module._SetInputModeGameOnly();
								
								if (launchCode != -1)
									{
										FocusCanvas()
									}
							}
						},
						onError: function(error) {
							console.error('Error showing ad:', error);
							Module._SetPauseState(0);
							if (launchCode < 1)
							{
								Module._SetInputModeGameOnly();
								if (launchCode != -1)
									{
										FocusCanvas()
									}
							}
						}
					}
				});
			} else {
				console.error('Yandex SDK or adv module not initialized');
			}
		}
		
		function ShowAdv2(launchCode) { // launchCode - отвечает за тип награды за рекламу. Коды < 1 отвечают за награду в игровом мире в режиме реального времени (где инпут надо поставить обратно в Game only)
			console.log('Ad showing');
			if (ysdk && ysdk.adv) {
				Module._SetPauseState(1);
				ysdk.adv.showRewardedVideo({
    				callbacks: {
						onOpen: () => {
							console.log('Video ad open.');
						},
						onRewarded: () => {
							console.log('Rewarded!');
							if (typeof Module !== 'undefined' && Module._MyAdCallbackFromJS) {
        						Module._MyAdCallbackFromJS(launchCode); // вызов C++ функции
    						} 
							else 
							{
        						console.log('C++ function not found!');
    						}
						},
						onClose: () => {
							console.log('Video ad closed.');
							Module._SetPauseState(0);
							if (launchCode < 1)
							{
							Module._SetInputModeGameOnly();
							}
						},
						onError: (e) => {
							console.log('Error while open video ad:', e);
							Module._SetPauseState(0);
							if (launchCode < 1)
							{
							Module._SetInputModeGameOnly();
							}
						}
					}
				});
			} else {
				console.error('Yandex SDK or adv module not initialized');
			}
		}

		function FocusCanvas() {
			const canvas = document.getElementById('canvas');
			if (canvas) {
				canvas.style.pointerEvents = "auto";
				canvas.focus();
				console.log('Canvas focused');

				const clickEvent = new MouseEvent("mousedown", {
					bubbles: true,
					cancelable: true,
					view: window,
				});

				const clickEvent2 = new MouseEvent("click", {
					bubbles: true,
					cancelable: true,
					view: window,
				});

				canvas.dispatchEvent(clickEvent);
				canvas.dispatchEvent(clickEvent2);

				console.log('Simulated click on Canvas');
			} else {
				console.error('Canvas not found');
			}
		}

		function checkLanguage() {
			if (ysdk && ysdk.environment && ysdk.environment.i18n) {
				const lang = ysdk.environment.i18n.lang;
				console.log("Detected language:", lang);

				let langCode = 0; // Default - English

				switch (lang) {
					case "ru":
						langCode = 1;
						break;
					case "tr":
						langCode = 2;
						break;
					case "uk":
						langCode = 3;
						break;
					case "kk":
						langCode = 4;
						break;
					case "be":
						langCode = 5;
						break;
					case "uz":
						langCode = 6;
						break;
					case "en":
					default:
						langCode = 0;
						break;
				}

				if (Module && Module._SpawnLanguageActor) {
					Module._SpawnLanguageActor(langCode);
				} else {
					console.error("C++ function not found!");
				}
			} else {
				console.error("YSDK Environment object not found!");
			}
		}

		function loadMessage() {
			YaGames.init()
				.then((ysdk) => {
					// Сообщаем платформе, что игра загрузилась и можно начинать играть.
					ysdk.features.LoadingAPI?.ready()
				})
				.catch(console.error);
		}