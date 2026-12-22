[WaveAnalyzer]
Measure=Plugin
Plugin=AudioAnalyzer
Type=Parent
ProcessingUnits=Main
Unit-Main=Channels Auto | Handlers Waveform | Filter none

Handler-Waveform=Type Waveform | Folder [#@]Visualizer\Images | Width [#SpectrogramW] | Height [#BarHeight] | UpdateRate 60 | Stationary false | BorderSize 1 | DefaultColorSpace sRGB255 | BackgroundColor 0,0,0,0 | WaveColor [#BarColor],200 | LineColor [#StrokeColor],20 | FadingRatio 0.4 | SilenceThreshold -70 | Transform dB, Map(From -20 : 0, to 0 : 1)
