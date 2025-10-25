function convert_to_ppm(in_png, out_ppm, N)
    if nargin < 3, N = 512; end
    if nargin < 2, out_ppm = 'lena_512.ppm'; end
    if nargin < 1, in_png = 'lena.png'; end
    assert(exist(in_png,'file')==2, 'Input image not found: %s', in_png);
    img = imread(in_png);
    if size(img,3) == 1
        img = repmat(img, [1 1 3]);
    end
    img = im2uint8(imresize(img, [N N], 'bilinear'));
    fid = fopen(out_ppm, 'w');
    assert(fid>0, 'Cannot open output: %s', out_ppm);
    fprintf(fid, 'P6\n%d %d\n255\n', N, N);
    fwrite(fid, permute(img, [2 1 3]), 'uint8');
    fclose(fid);
    fprintf('Wrote %s (%dx%d P6 PPM)\n', out_ppm, N, N);
end
