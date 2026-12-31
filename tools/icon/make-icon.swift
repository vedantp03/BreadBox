// Cuts a square picture into the shape of a Mac icon, in every size macOS asks for.
// Usage: make-icon PICTURE.svg ICONSET_FOLDER
import AppKit

guard CommandLine.arguments.count == 3, let picture = NSImage(contentsOfFile: CommandLine.arguments[1]) else {
    fatalError("usage: make-icon PICTURE.svg ICONSET_FOLDER")
}

func draw(pixels: Int) -> CGImage {
    let ctx = CGContext(data: nil, width: pixels, height: pixels, bitsPerComponent: 8, bytesPerRow: 0,
                        space: CGColorSpace(name: CGColorSpace.sRGB)!, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    // Apple's icon grid is an 824 square centred in 1024. Whole pixels keep small sizes sharp.
    let inset = (CGFloat(pixels) * 100 / 1024).rounded(.down)
    let plate = CGRect(x: inset, y: inset, width: CGFloat(pixels) - 2 * inset, height: CGFloat(pixels) - 2 * inset)
    let corner = plate.width * 0.225
    ctx.addPath(CGPath(roundedRect: plate, cornerWidth: corner, cornerHeight: corner, transform: nil))
    ctx.clip()
    NSGraphicsContext.current = NSGraphicsContext(cgContext: ctx, flipped: false)
    picture.draw(in: plate)
    return ctx.makeImage()!
}

let out = URL(fileURLWithPath: CommandLine.arguments[2])
for points in [16, 32, 128, 256, 512] {
    for density in [1, 2] {
        let name = "icon_\(points)x\(points)\(density == 2 ? "@2x" : "").png"
        let png = NSBitmapImageRep(cgImage: draw(pixels: points * density)).representation(using: .png, properties: [:])!
        try png.write(to: out.appendingPathComponent(name))
    }
}
