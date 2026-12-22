[SpectrogramAnalyzer]
Measure=Plugin
Plugin=AudioAnalyzer
Type=Parent
ProcessingUnits=Main
Unit-Main=Channels Auto | Handlers FFT -> Resampler -> CascadeTransformer, UniformBlur(CascadeTransformer), Transformer(UniformBlur) -> Spectrogram | Filter none

Handler-FFT=Type FFT | BinWidth #BinWidth# | OverlapBoost #OverlapBoost# | CascadesCount #CascadesCount# | WindowFunction #WindowFunction#
Handler-Resampler=Type BandResampler | Bands Log(Count #BarHeight#, FreqMin #FreqMin#, FreqMax #FreqMax#) | CubicInterpolation true
Handler-CascadeTransformer=Type BandCascadeTransformer | MixFunction Average | MinWeight 0.01 | TargetWeight 2
Handler-UniformBlur=Type UniformBlur | Radius #BlurRadius#
Handler-Transformer=Type ValueTransformer | Transform dB, Map(From -60 : 0), Clamp(to 0 : 1)
;Handler-Spectrogram=Type Spectrogram | Folder #@#Visualizer\Images | UpdateRate 20 | SilenceThreshold -50 | Stationary false | BorderSize 0 | DefaultColorSpace sRGB255 | MixMode hsl | FadingRatio 0.33 | BorderColor @sRGB255 255, 171, 92 | Colors 0.0: @srgb255 0,0,0,0; 0.06: @srgb255 20,10,90,170; 0.14: @srgb255 0,80,255,255; 0.22: @srgb255 0,210,230,255; 0.30: @srgb255 30,230,60,255; 0.40: @srgb255 255,235,0,255; 0.52: @srgb255 255,120,0,255; 0.65: @srgb255 255,0,40,255; 0.80: @srgb255 230,0,200,255; 1.0: @srgb255 255,255,255,255
; Colors come from SpectrogramColors<FillType> in VariablesVisualizer.inc, picked by the Fill setting.
Handler-Spectrogram=Type Spectrogram | Folder #@#Visualizer\Images | UpdateRate 20 | SilenceThreshold -50 | Stationary false | BorderSize 0 | DefaultColorSpace sRGB255 | MixMode hsl | FadingRatio 0.33 | BorderColor @sRGB255 255, 171, 92 | Colors [#SpectrogramColors[#FillType]]
;Handler-Spectrogram=Type Spectrogram | Folder #@#Visualizer\Images | UpdateRate 20 | SilenceThreshold -50 | Stationary false | BorderSize 0 | DefaultColorSpace sRGB255 | MixMode hsl | FadingRatio 0.33 | BorderColor @sRGB255 255, 171, 92 | Colors 0.25: @srgb255 #BGColor#; 0.50: @srgb255 #BarColor#,255; 0.75: @srgb255 #StrokeColor#,255; 1.0: @srgb255 255,255,255,255
